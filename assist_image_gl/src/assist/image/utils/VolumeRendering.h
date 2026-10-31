#pragma once

#include <assist/image/utils/VolumeRenderingModel.h>
#include <assist/core/type/Quat.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/visual/OpenglFactory.h>

#include <GL/glew.h>
#include <GL/gl.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <vector>

namespace assist::image::utils {

class VolumeRenderingGL : public assist::gl::VisualModel<VolumeRendering> {
public:
    explicit VolumeRenderingGL(VolumeRendering* model)
        : assist::gl::VisualModel<VolumeRendering>(model) {}

    ~VolumeRenderingGL() override {
        if (m_texture && glGetString(GL_VERSION))
            glDeleteTextures(1, &m_texture);
    }

    void computeBBox(assist::gl::BoundingBox& bbox) override
    {
        if (!getThis()->d_volume.isConnected())
            return;
        const auto& volume = getThis()->d_volume.getValue();
        if (volume.empty())
            return;

        Vec3d o, x, y, z;
        volumeAxes(volume, o, x, y, z);
        bbox.include(o);
        bbox.include(add(o, x));
        bbox.include(add(o, y));
        bbox.include(add(o, z));
        bbox.include(add(add(o, x), y));
        bbox.include(add(add(o, x), z));
        bbox.include(add(add(o, y), z));
        bbox.include(add(add(add(o, x), y), z));
    }

    void drawTransparent(gl::VisualFlags*) override
    {
        if (!getThis()->d_volume.isConnected())
            return;
        const auto& volume = getThis()->d_volume.getValue();
        if (volume.empty() || volume.width() == 0 || volume.height() == 0 || volume.volumeDepth() == 0)
            return;

        if (isDirty())
            updateTexture();
        if (!m_texture)
            return;

        Vec3d o, x, y, z;
        volumeAxes(volume, o, x, y, z);

        glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_TEXTURE_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT);
        glDisable(GL_LIGHTING);
        glDisable(GL_DEPTH_TEST);
        glDepthMask(GL_FALSE);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_3D);
        glBindTexture(GL_TEXTURE_3D, m_texture);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        if (getThis()->p_showVolume.getValue())
            drawVolume(o, x, y, z);

        glColor4f(1.f, 1.f, 1.f,
                  static_cast<float>(clamp01(getThis()->p_sliceOpacity.getValue())));
        if (getThis()->p_showAxial.getValue())
            drawPlane(2, clamp01(getThis()->p_axialPosition.getValue()), o, x, y, z);
        if (getThis()->p_showCoronal.getValue())
            drawPlane(1, clamp01(getThis()->p_coronalPosition.getValue()), o, x, y, z);
        if (getThis()->p_showSagittal.getValue())
            drawPlane(0, clamp01(getThis()->p_sagittalPosition.getValue()), o, x, y, z);

        glBindTexture(GL_TEXTURE_3D, 0);
        glPopAttrib();
    }

private:
    static Vec3d add(const Vec3d& a, const Vec3d& b) {
        return Vec3d(a[0] + b[0], a[1] + b[1], a[2] + b[2]);
    }

    static Vec3d scale(const Vec3d& v, double s) {
        return Vec3d(v[0] * s, v[1] * s, v[2] * s);
    }

    static double dot(const Vec3d& a, const Vec3d& b) {
        return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
    }

    static double norm(const Vec3d& v) {
        return std::sqrt(dot(v, v));
    }

    static Vec3d normalized(const Vec3d& v) {
        const double n = norm(v);
        return n > 1e-15 ? scale(v, 1.0 / n) : Vec3d(0.0, 0.0, 0.0);
    }

    static double clamp01(double v) {
        return std::clamp(v, 0.0, 1.0);
    }

    void volumeAxes(const BaseImageData& volume, Vec3d& origin, Vec3d& x, Vec3d& y, Vec3d& z) const
    {
        const bool hasTransform = getThis()->d_transform.isConnected();
        const Vec3d originOffset = getThis()->p_origin.getValue();
        const Vec3d spacing = hasTransform ? getThis()->d_transform.getValue().getScale() : getThis()->p_spacing.getValue();
        const Vec3d rotation = getThis()->p_rotation.getValue();
        const Quatd q = hasTransform ? getThis()->d_transform.getValue().getOrientation()
                                     : Quat::fromEuler(rotation[0], rotation[1], rotation[2]);
        origin = hasTransform ? add(getThis()->d_transform.getValue().getPos(), originOffset) : originOffset;

        x = q.rotate(Vec3d(spacing[0] * static_cast<double>(volume.width()), 0.0, 0.0));
        y = q.rotate(Vec3d(0.0, spacing[1] * static_cast<double>(volume.height()), 0.0));
        z = q.rotate(Vec3d(0.0, 0.0, spacing[2] * static_cast<double>(volume.volumeDepth())));
    }

    bool isDirty() const
    {
        const auto& v = getThis()->d_volume.getValue();
        return m_texture == 0 ||
               getThis()->d_volume.getNbModification() != m_nmodifs ||
               v.width() != m_width || v.height() != m_height ||
               v.volumeDepth() != m_volumeDepth || v.channels() != m_channels ||
               v.depth() != m_depth ||
               getThis()->p_autoNormalize.getValue() != m_autoNormalize ||
               getThis()->p_windowMin.getValue() != m_windowMin ||
               getThis()->p_windowMax.getValue() != m_windowMax;
    }

    template<class T>
    void scalarRange(const T* data, size_t count, double& lo, double& hi) const
    {
        if (!getThis()->p_autoNormalize.getValue()) {
            lo = getThis()->p_windowMin.getValue();
            hi = getThis()->p_windowMax.getValue();
            if (hi <= lo)
                hi = lo + 1.0;
            return;
        }

        lo = std::numeric_limits<double>::infinity();
        hi = -std::numeric_limits<double>::infinity();
        for (size_t i = 0; i < count; ++i) {
            const double v = static_cast<double>(data[i]);
            if (!std::isfinite(v))
                continue;
            lo = std::min(lo, v);
            hi = std::max(hi, v);
        }
        if (!std::isfinite(lo) || !std::isfinite(hi)) {
            lo = 0.0;
            hi = 1.0;
        } else if (hi <= lo) {
            hi = lo + 1.0;
        }
    }

    template<class T>
    void buildScalarRGBA(const T* data, size_t voxels)
    {
        double lo, hi;
        scalarRange(data, voxels, lo, hi);
        const double inv = 255.0 / (hi - lo);
        m_rgba.resize(voxels * 4);
        for (size_t i = 0; i < voxels; ++i) {
            const double value = static_cast<double>(data[i]);
            const double mapped = std::isfinite(value) ? (value - lo) * inv : 0.0;
            const auto u = static_cast<unsigned char>(std::clamp(mapped, 0.0, 255.0));
            m_rgba[4 * i + 0] = u;
            m_rgba[4 * i + 1] = u;
            m_rgba[4 * i + 2] = u;
            m_rgba[4 * i + 3] = u;
        }
    }

    void updateTexture()
    {
        const auto& volume = getThis()->d_volume.getValue();
        m_nmodifs = getThis()->d_volume.getNbModification();
        m_width = volume.width();
        m_height = volume.height();
        m_volumeDepth = volume.volumeDepth();
        m_channels = volume.channels();
        m_depth = volume.depth();
        m_autoNormalize = getThis()->p_autoNormalize.getValue();
        m_windowMin = getThis()->p_windowMin.getValue();
        m_windowMax = getThis()->p_windowMax.getValue();

        const size_t voxels = static_cast<size_t>(m_width) * m_height * m_volumeDepth;
        if (voxels == 0)
            return;

        if (m_channels == 1 && m_depth == 1) {
            buildScalarRGBA(reinterpret_cast<const std::uint8_t*>(volume.data()), voxels);
        } else if (m_channels == 1 && m_depth == sizeof(std::uint16_t)) {
            buildScalarRGBA(reinterpret_cast<const std::uint16_t*>(volume.data()), voxels);
        } else if (m_channels == 1 && m_depth == sizeof(float)) {
            buildScalarRGBA(reinterpret_cast<const float*>(volume.data()), voxels);
        } else if ((m_channels == 3 || m_channels == 4) && m_depth == 1) {
            m_rgba.resize(voxels * 4);
            const auto* src = volume.data();
            for (size_t i = 0; i < voxels; ++i) {
                const unsigned char r = src[m_channels * i + 0];
                const unsigned char g = src[m_channels * i + 1];
                const unsigned char b = src[m_channels * i + 2];
                m_rgba[4 * i + 0] = r;
                m_rgba[4 * i + 1] = g;
                m_rgba[4 * i + 2] = b;
                m_rgba[4 * i + 3] = m_channels == 4
                    ? src[m_channels * i + 3]
                    : static_cast<unsigned char>(std::max({r, g, b}));
            }
        } else {
            if (m_texture) {
                glDeleteTextures(1, &m_texture);
                m_texture = 0;
            }
            return;
        }

        if (!m_texture)
            glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_3D, m_texture);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_3D, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glTexImage3D(GL_TEXTURE_3D, 0, GL_RGBA8,
                     static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), static_cast<GLsizei>(m_volumeDepth),
                     0, GL_RGBA, GL_UNSIGNED_BYTE, m_rgba.data());
        glBindTexture(GL_TEXTURE_3D, 0);
    }

    static void vertexTex(const Vec3d& p, double u, double v, double w)
    {
        glTexCoord3d(u, v, w);
        glVertex3dv(p.data());
    }

    void drawPlane(unsigned axis, double t, const Vec3d& o,
                   const Vec3d& x, const Vec3d& y, const Vec3d& z) const
    {
        glBegin(GL_QUADS);
        if (axis == 2) {
            const Vec3d oz = add(o, scale(z, t));
            vertexTex(oz, 0, 0, t);
            vertexTex(add(oz, y), 0, 1, t);
            vertexTex(add(add(oz, x), y), 1, 1, t);
            vertexTex(add(oz, x), 1, 0, t);
        } else if (axis == 1) {
            const Vec3d oy = add(o, scale(y, t));
            vertexTex(oy, 0, t, 0);
            vertexTex(add(oy, z), 0, t, 1);
            vertexTex(add(add(oy, x), z), 1, t, 1);
            vertexTex(add(oy, x), 1, t, 0);
        } else {
            const Vec3d ox = add(o, scale(x, t));
            vertexTex(ox, t, 0, 0);
            vertexTex(add(ox, y), t, 1, 0);
            vertexTex(add(add(ox, y), z), t, 1, 1);
            vertexTex(add(ox, z), t, 0, 1);
        }
        glEnd();
    }

    void drawVolume(const Vec3d& o, const Vec3d& x, const Vec3d& y, const Vec3d& z) const
    {
        GLdouble modelview[16];
        glGetDoublev(GL_MODELVIEW_MATRIX, modelview);
        const Vec3d viewDirection = normalized(Vec3d(-modelview[2], -modelview[6], -modelview[10]));
        const Vec3d axisDir[3] = { normalized(x), normalized(y), normalized(z) };

        unsigned axis = 0;
        double best = std::abs(dot(viewDirection, axisDir[0]));
        for (unsigned i = 1; i < 3; ++i) {
            const double score = std::abs(dot(viewDirection, axisDir[i]));
            if (score > best) {
                best = score;
                axis = i;
            }
        }

        const unsigned samples = std::max(2u, getThis()->p_samples.getValue());
        const double opacity = std::clamp(getThis()->p_opacity.getValue(), 0.0, 1.0);
        glColor4f(1.f, 1.f, 1.f, static_cast<float>(opacity));
        glDepthMask(GL_FALSE);

        const bool forward = dot(viewDirection, axisDir[axis]) < 0.0;
        for (unsigned i = 0; i < samples; ++i) {
            const double u = static_cast<double>(i) / static_cast<double>(samples - 1);
            const double t = forward ? u : (1.0 - u);
            drawPlane(axis, t, o, x, y, z);
        }

    }

    GLuint m_texture = 0;
    unsigned m_width = 0;
    unsigned m_height = 0;
    unsigned m_volumeDepth = 0;
    unsigned m_channels = 0;
    unsigned m_depth = 0;
    unsigned m_nmodifs = 0;
    bool m_autoNormalize = true;
    double m_windowMin = 0.0;
    double m_windowMax = 1.0;
    std::vector<unsigned char> m_rgba;
};

} // namespace assist::image::utils
