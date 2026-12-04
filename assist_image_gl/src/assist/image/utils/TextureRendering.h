#pragma once

#include <assist/image/utils/TextureRenderingModel.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/visual/OpenglFactory.h>

#include <GL/glew.h>
#include <GL/gl.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <limits>
#include <type_traits>
#include <vector>

namespace assist::image::utils {

class TextureRenderingGL : public assist::gl::VisualModel<TextureRendering> {
public:
    Params<bool> d_activated;
    Params<Vec4d> d_drawcolor;

    explicit TextureRenderingGL(TextureRendering* r)
        : assist::gl::VisualModel<TextureRendering>(r)
        , d_activated(_init(true, "activated", "Draw the image plane"))
        , d_drawcolor(_init(Vec4d(1.0, 1.0, 1.0, 1.0), "drawcolor", "Texture modulation color and opacity"))
    {}

    std::string getDisplayCategory() const override {
        const auto& viewCategory = d_category.getValue();
        return viewCategory.empty() ? getThis()->d_category.getValue() : viewCategory;
    }

    ~TextureRenderingGL() override {
        // Scene/window teardown may happen after the GLFW context is released.
        // An empty image never creates a texture, and GL deletion must not be
        // called without a live current context.
        if (m_textureImage && glGetString(GL_VERSION))
            glDeleteTextures(1, &m_textureImage);
    }

    void computeBBox(assist::gl::BoundingBox& bbox) override {
        if (!d_activated.getValue() || !getThis()->d_corners.isConnected())
            return;

        const auto& corners = getThis()->d_corners.getValue();
        bbox.include(corners.getP00());
        bbox.include(corners.getPX0());
        bbox.include(corners.getPXY());
        bbox.include(corners.getP0Y());
    }

    void draw(gl::VisualFlags*) override {
        if (!d_activated.getValue())
            return;
        if (!getThis()->d_inputImage.isConnected() || !getThis()->d_corners.isConnected())
            return;

        const auto& image = getThis()->d_inputImage.getValue();
        if (image.volumeDepth() != 1 || image.empty())
            return;

        ScopedFixedFunctionState state;

        if (isDirty())
            updateTexture();
        if (!m_textureImage)
            return;

        const auto& corners = getThis()->d_corners.getValue();
        const Vector3& p1 = getThis()->d_flipImage.getValue() ? corners.getP0Y() : corners.getP00();
        const Vector3& p2 = getThis()->d_flipImage.getValue() ? corners.getP00() : corners.getP0Y();
        const Vector3& p3 = getThis()->d_flipImage.getValue() ? corners.getPX0() : corners.getPXY();
        const Vector3& p4 = getThis()->d_flipImage.getValue() ? corners.getPXY() : corners.getPX0();

        // Render the detector on both sides. The plane is a projection result,
        // not a one-sided polygon whose winding depends on the camera.
        glDisable(GL_LIGHTING);
        glDisable(GL_CULL_FACE);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, m_textureImage);
        glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);

        const auto color = d_drawcolor.getValue();
        const auto sceneColor = getThis()->d_drawcolor.getValue();
        glColor4f(static_cast<float>(color[0] * sceneColor[0]), static_cast<float>(color[1] * sceneColor[1]),
                  static_cast<float>(color[2] * sceneColor[2]), static_cast<float>(color[3] * sceneColor[3]));

        // transparent pixels write neither colour nor depth
        glEnable(GL_ALPHA_TEST);
        glAlphaFunc(GL_GREATER, 0.5f);

        glBegin(GL_QUADS);
        glTexCoord2f(0.f, 0.f); glVertex3dv(p1.data());
        glTexCoord2f(0.f, 1.f); glVertex3dv(p2.data());
        glTexCoord2f(1.f, 1.f); glVertex3dv(p3.data());
        glTexCoord2f(1.f, 0.f); glVertex3dv(p4.data());
        glEnd();

        glDisable(GL_ALPHA_TEST);
        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
        glColor4f(1.f, 1.f, 1.f, 1.f);
    }

public:
    // Explicit upload hook used by OpenGL regression tests. Normal rendering
    // calls the same path lazily from draw().
    void updateTexture() { updateTextureImpl(); }

private:
    struct ScopedFixedFunctionState {
        GLint program = 0;
        GLint activeTexture = GL_TEXTURE0;

        ScopedFixedFunctionState() {
            glGetIntegerv(GL_CURRENT_PROGRAM, &program);
            glGetIntegerv(GL_ACTIVE_TEXTURE, &activeTexture);
            glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_LIGHTING_BIT |
                         GL_COLOR_BUFFER_BIT | GL_CURRENT_BIT | GL_DEPTH_BUFFER_BIT);
            glUseProgram(0);
            GLint textureUnits = 1;
            glGetIntegerv(GL_MAX_TEXTURE_UNITS, &textureUnits);
            for (GLint unit = 1; unit < textureUnits; ++unit) {
                glActiveTexture(GL_TEXTURE0 + unit);
                glDisable(GL_TEXTURE_2D);
                glDisable(GL_TEXTURE_CUBE_MAP);
            }
            glActiveTexture(GL_TEXTURE0);
        }

        ~ScopedFixedFunctionState() {
            glPopAttrib();
            glUseProgram(static_cast<GLuint>(program));
            glActiveTexture(static_cast<GLenum>(activeTexture));
        }
    };

    bool isDirty() const {
        const auto& image = getThis()->d_inputImage.getValue();
        return m_textureImage == 0 ||
               getThis()->d_inputImage.getNbModification() != m_nmodifs ||
               image.width() != m_width || image.height() != m_height ||
               image.channels() != m_channels || image.depth() != m_depth ||
               image.volumeDepth() != m_volumeDepth ||
               image.pixelType() != m_pixelType ||
               image.rowStrideBytes() != m_rowStride ||
               getThis()->d_bgr.getValue() != m_bgr ||
               getThis()->d_autoNormalizeScalar.getValue() != m_autoNormalize ||
               getThis()->d_windowMin.getValue() != m_windowMin ||
               getThis()->d_windowMax.getValue() != m_windowMax;
    }

    template<class T>
    bool scalarRange(const BaseImageData& image, double& lo, double& hi) const
    {
        const auto* base = image.data();
        if (!base)
            return false;

        lo = std::numeric_limits<double>::infinity();
        hi = -std::numeric_limits<double>::infinity();

        for (unsigned y = 0; y < image.height(); ++y) {
            const auto* row = reinterpret_cast<const T*>(
                base + static_cast<std::size_t>(y) * image.rowStrideBytes());
            for (unsigned x = 0; x < image.width(); ++x) {
                const double value = static_cast<double>(row[x]);
                if constexpr (std::is_floating_point_v<T>) {
                    if (!std::isfinite(value))
                        continue;
                }
                lo = std::min(lo, value);
                hi = std::max(hi, value);
            }
        }
        return std::isfinite(lo) && std::isfinite(hi);
    }

    /**
     * Resolve the scalar display interval in the value domain seen by the
     * OpenGL pixel-transfer stage. Unsigned integer source values are converted
     * by OpenGL to [0,1] before RED_SCALE/RED_BIAS are applied, hence the
     * explicit normalization of their min/max here.
     */
    bool scalarDisplayInterval(const BaseImageData& image, double& lo, double& hi) const
    {
        bool valid = false;
        if (getThis()->d_autoNormalizeScalar.getValue()) {
            switch (image.pixelType()) {
            case PixelType::UInt8:
                valid = scalarRange<std::uint8_t>(image, lo, hi);
                if (valid) { lo /= 255.0; hi /= 255.0; }
                break;
            case PixelType::UInt16:
                valid = scalarRange<std::uint16_t>(image, lo, hi);
                if (valid) { lo /= 65535.0; hi /= 65535.0; }
                break;
            case PixelType::Float32:
                valid = scalarRange<float>(image, lo, hi);
                break;
            case PixelType::Float64:
                valid = scalarRange<double>(image, lo, hi);
                break;
            case PixelType::Unknown:
                if (image.depth() == sizeof(float))
                    valid = scalarRange<float>(image, lo, hi);
                else if (image.depth() == sizeof(std::uint16_t)) {
                    valid = scalarRange<std::uint16_t>(image, lo, hi);
                    if (valid) { lo /= 65535.0; hi /= 65535.0; }
                } else if (image.depth() == 1) {
                    valid = scalarRange<std::uint8_t>(image, lo, hi);
                    if (valid) { lo /= 255.0; hi /= 255.0; }
                }
                break;
            default:
                break;
            }
        } else if (image.pixelType() == PixelType::Float32 ||
                   image.pixelType() == PixelType::Float64 ||
                   (image.pixelType() == PixelType::Unknown && image.depth() == sizeof(float))) {
            lo = getThis()->d_windowMin.getValue();
            hi = getThis()->d_windowMax.getValue();
            valid = std::isfinite(lo) && std::isfinite(hi) && hi > lo;
        }

        if (!valid)
            return false;
        if (hi <= lo)
            hi = lo + 1.0;
        return true;
    }

    template<class T>
    const void* normalizeScalarToByte(const BaseImageData& image, double lo, double hi)
    {
        if (!std::isfinite(lo) || !std::isfinite(hi) || hi <= lo)
            return nullptr;

        const auto* base = image.data();
        if (!base)
            return nullptr;

        const std::size_t count =
            static_cast<std::size_t>(image.width()) * image.height();
        // Optional RGBA output (L, L, L, alpha): the no-data marker (lowest float) becomes transparent.
        // RGBA, because the fixed pipeline forces alpha to 1 for RED/RG textures.
        const bool mask = std::is_floating_point_v<T> && getThis()->d_transparentNoData.getValue();
        const std::size_t channels = mask ? 4 : 1;
        m_scalarAlpha = mask;
        m_scalarStaging.resize(count * channels);
        const double inv = 1.0 / (hi - lo);

        for (unsigned y = 0; y < image.height(); ++y) {
            const auto* row = reinterpret_cast<const T*>(
                base + static_cast<std::size_t>(y) * image.rowStrideBytes());
            auto* dst = m_scalarStaging.data() +
                        static_cast<std::size_t>(y) * image.width() * channels;
            for (unsigned x = 0; x < image.width(); ++x) {
                const double value = static_cast<double>(row[x]);
                if (mask)
                    dst[x * 4 + 3] = (row[x] == std::numeric_limits<T>::lowest()) ? 0 : 255;
                if constexpr (std::is_floating_point_v<T>) {
                    if (!std::isfinite(value)) {
                        dst[x * channels] = 0;
                        if (mask) dst[x * 4 + 1] = dst[x * 4 + 2] = 0;
                        continue;
                    }
                }
                const double normalized = std::clamp((value - lo) * inv, 0.0, 1.0);
                dst[x * channels] = static_cast<std::uint8_t>(std::lround(normalized * 255.0));
                if (mask) dst[x * 4 + 1] = dst[x * 4 + 2] = dst[x * 4];
            }
        }

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        return m_scalarStaging.data();
    }

    bool prepareUnpack(const BaseImageData& image, const void*& upload)
    {
        upload = image.data();
        if (!upload)
            return false;

        const std::size_t bytesPerPixel =
            static_cast<std::size_t>(image.channels()) * image.depth();
        const std::size_t packedRow =
            static_cast<std::size_t>(image.width()) * bytesPerPixel;
        const std::size_t stride = image.rowStrideBytes();
        if (stride < packedRow)
            return false;

        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        if (stride == packedRow) {
            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
            return true;
        }

        if (bytesPerPixel != 0 && stride % bytesPerPixel == 0) {
            glPixelStorei(GL_UNPACK_ROW_LENGTH,
                          static_cast<GLint>(stride / bytesPerPixel));
            return true;
        }

        // Compatibility fallback for an unusual byte stride that cannot be
        // represented by GL_UNPACK_ROW_LENGTH. Normal cv::Mat strides and
        // gVXR's packed fluence remain zero-copy on the CPU side.
        m_byteStaging.resize(packedRow * image.height());
        const auto* source = image.data();
        for (unsigned y = 0; y < image.height(); ++y) {
            std::memcpy(
                m_byteStaging.data() + static_cast<std::size_t>(y) * packedRow,
                source + static_cast<std::size_t>(y) * stride,
                packedRow);
        }
        upload = m_byteStaging.data();
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        return true;
    }

    void updateTextureImpl()
    {
        const auto& image = getThis()->d_inputImage.getValue();
        m_nmodifs = getThis()->d_inputImage.getNbModification();

        const bool shapeChanged = m_width != image.width() || m_height != image.height() ||
                                  m_channels != image.channels() || m_depth != image.depth() ||
                                  m_volumeDepth != image.volumeDepth() ||
                                  m_pixelType != image.pixelType();
        if (shapeChanged && m_textureImage) {
            glDeleteTextures(1, &m_textureImage);
            m_textureImage = 0;
        }

        m_width = image.width();
        m_height = image.height();
        m_channels = image.channels();
        m_depth = image.depth();
        m_volumeDepth = image.volumeDepth();
        m_pixelType = image.pixelType();
        m_rowStride = image.rowStrideBytes();
        m_bgr = getThis()->d_bgr.getValue();
        m_autoNormalize = getThis()->d_autoNormalizeScalar.getValue();
        m_windowMin = getThis()->d_windowMin.getValue();
        m_windowMax = getThis()->d_windowMax.getValue();

        if (m_width == 0 || m_height == 0 || m_channels == 0 ||
            m_volumeDepth != 1 || !image.data())
            return;

        if (m_textureImage == 0)
            glGenTextures(1, &m_textureImage);

        GLint previousUnpackAlignment = 4;
        GLint previousUnpackRowLength = 0;
        glGetIntegerv(GL_UNPACK_ALIGNMENT, &previousUnpackAlignment);
        glGetIntegerv(GL_UNPACK_ROW_LENGTH, &previousUnpackRowLength);

        glBindTexture(GL_TEXTURE_2D, m_textureImage);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

        const void* upload = nullptr;
        if (!prepareUnpack(image, upload)) {
            glPixelStorei(GL_UNPACK_ROW_LENGTH, previousUnpackRowLength);
            glPixelStorei(GL_UNPACK_ALIGNMENT, previousUnpackAlignment);
            glBindTexture(GL_TEXTURE_2D, 0);
            return;
        }

        if (m_channels == 1) {
            GLenum internalFormat = 0;
            GLenum type = 0;

            // Keep already display-ready scalar buffers on the direct upload
            // path. In particular, X-ray publishes flat-fielded Float32 values
            // in [0,1], so no CPU copy is needed for normal rendering.
            m_scalarAlpha = false;
            bool needsDisplayConversion = getThis()->d_autoNormalizeScalar.getValue();
            double lo = 0.0;
            double hi = 1.0;

            if (!needsDisplayConversion &&
                (image.pixelType() == PixelType::Float32 ||
                 image.pixelType() == PixelType::Float64 ||
                 (image.pixelType() == PixelType::Unknown && m_depth == sizeof(float)))) {
                lo = getThis()->d_windowMin.getValue();
                hi = getThis()->d_windowMax.getValue();
                needsDisplayConversion = !(lo == 0.0 && hi == 1.0);
            }

            if (needsDisplayConversion) {
                if (getThis()->d_autoNormalizeScalar.getValue()) {
                    if (!scalarDisplayInterval(image, lo, hi)) {
                        glPixelStorei(GL_UNPACK_ROW_LENGTH, previousUnpackRowLength);
                        glPixelStorei(GL_UNPACK_ALIGNMENT, previousUnpackAlignment);
                        glBindTexture(GL_TEXTURE_2D, 0);
                        return;
                    }
                    // scalarDisplayInterval expresses integer auto-ranges in
                    // normalized OpenGL units. Convert them back to the native
                    // CPU value domain because the fallback below reads the
                    // original samples directly.
                    if (image.pixelType() == PixelType::UInt8) {
                        lo *= 255.0; hi *= 255.0;
                    } else if (image.pixelType() == PixelType::UInt16) {
                        lo *= 65535.0; hi *= 65535.0;
                    }
                }

                switch (image.pixelType()) {
                case PixelType::UInt8:
                    upload = normalizeScalarToByte<std::uint8_t>(image, lo, hi);
                    break;
                case PixelType::UInt16:
                    upload = normalizeScalarToByte<std::uint16_t>(image, lo, hi);
                    break;
                case PixelType::Float32:
                    upload = normalizeScalarToByte<float>(image, lo, hi);
                    break;
                case PixelType::Float64:
                    upload = normalizeScalarToByte<double>(image, lo, hi);
                    break;
                case PixelType::Unknown:
                    if (m_depth == sizeof(float))
                        upload = normalizeScalarToByte<float>(image, lo, hi);
                    else if (m_depth == sizeof(std::uint16_t))
                        upload = normalizeScalarToByte<std::uint16_t>(image, lo, hi);
                    else if (m_depth == 1)
                        upload = normalizeScalarToByte<std::uint8_t>(image, lo, hi);
                    else
                        upload = nullptr;
                    break;
                default:
                    upload = nullptr;
                    break;
                }
                internalFormat = m_scalarAlpha ? GL_RGBA8 : GL_R8;
                type = GL_UNSIGNED_BYTE;
            } else {
                switch (image.pixelType()) {
                case PixelType::UInt8:
                    internalFormat = GL_R8;
                    type = GL_UNSIGNED_BYTE;
                    break;
                case PixelType::UInt16:
                    internalFormat = GL_R16;
                    type = GL_UNSIGNED_SHORT;
                    break;
                case PixelType::Float32:
                    // Float source -> normalized byte texture is a standard
                    // OpenGL conversion. Values are already in [0,1].
                    internalFormat = GL_R8;
                    type = GL_FLOAT;
                    break;
                case PixelType::Float64:
                    // GL_DOUBLE is not a legal glTexImage2D source type in the
                    // compatibility target used here. Convert only this rare
                    // path; normal X-ray/US Float32 views remain direct.
                    upload = normalizeScalarToByte<double>(image, 0.0, 1.0);
                    internalFormat = m_scalarAlpha ? GL_RGBA8 : GL_R8;
                    type = GL_UNSIGNED_BYTE;
                    break;
                case PixelType::Unknown:
                    if (m_depth == sizeof(float)) {
                        internalFormat = GL_R8;
                        type = GL_FLOAT;
                    } else if (m_depth == sizeof(std::uint16_t)) {
                        internalFormat = GL_R16;
                        type = GL_UNSIGNED_SHORT;
                    } else if (m_depth == 1) {
                        internalFormat = GL_R8;
                        type = GL_UNSIGNED_BYTE;
                    }
                    break;
                default:
                    break;
                }
            }

            if (internalFormat == 0 || type == 0 || !upload) {
                glPixelStorei(GL_UNPACK_ROW_LENGTH, previousUnpackRowLength);
                glPixelStorei(GL_UNPACK_ALIGNMENT, previousUnpackAlignment);
                glBindTexture(GL_TEXTURE_2D, 0);
                glDeleteTextures(1, &m_textureImage);
                m_textureImage = 0;
                return;
            }

            glTexImage2D(GL_TEXTURE_2D, 0, internalFormat,
                         static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), 0,
                         m_scalarAlpha ? GL_RGBA : GL_RED, type, upload);

            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_R, GL_RED);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_G, m_scalarAlpha ? GL_GREEN : GL_RED);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_B, m_scalarAlpha ? GL_BLUE : GL_RED);
            glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_SWIZZLE_A, m_scalarAlpha ? GL_ALPHA : GL_ONE);
        } else if (m_depth == 1 && (m_channels == 3 || m_channels == 4)) {
            // Historical OpenCV/RGB/BGR byte-image path: unchanged.
            const GLenum format = m_channels == 3
                                      ? (getThis()->d_bgr.getValue() ? GL_BGR : GL_RGB)
                                      : (getThis()->d_bgr.getValue() ? GL_BGRA : GL_RGBA);
            const GLenum internalFormat = m_channels == 3 ? GL_RGB8 : GL_RGBA8;
            glTexImage2D(GL_TEXTURE_2D, 0, internalFormat,
                         static_cast<GLsizei>(m_width), static_cast<GLsizei>(m_height), 0,
                         format, GL_UNSIGNED_BYTE, upload);
        } else {
            glBindTexture(GL_TEXTURE_2D, 0);
            glDeleteTextures(1, &m_textureImage);
            m_textureImage = 0;
        }

        glPixelStorei(GL_UNPACK_ROW_LENGTH, previousUnpackRowLength);
        glPixelStorei(GL_UNPACK_ALIGNMENT, previousUnpackAlignment);
    }

    unsigned m_textureImage = 0;
    unsigned m_width = 0;
    unsigned m_height = 0;
    unsigned m_channels = 0;
    unsigned m_depth = 0;
    unsigned m_volumeDepth = 0;
    unsigned m_nmodifs = 0;
    PixelType m_pixelType = PixelType::Unknown;
    std::size_t m_rowStride = 0;
    bool m_bgr = false;
    bool m_autoNormalize = false;
    double m_windowMin = 0.0;
    double m_windowMax = 1.0;
    std::vector<unsigned char> m_byteStaging;
    std::vector<std::uint8_t> m_scalarStaging;
    bool m_scalarAlpha = false;   // m_scalarStaging holds RGBA pixels (L, L, L, alpha)
};

} // namespace assist::image::utils
