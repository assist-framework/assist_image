#pragma once

#include <assist/visual/imgui.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/image/data/ImageData.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstring>
#include <limits>
#include <type_traits>
#include <vector>

namespace assist::image {

template <class T>
class ImageDataWidget : public visual::TBaseWidgetData<T> {
public:

    ImageDataWidget(core::Base * d)
    : visual::TBaseWidgetData<T>(d)
    , m_lastNumberOfModification(-1) {}

    ~ImageDataWidget() override {
        // Widgets may be destroyed after their GLFW window/context is gone.
        // Creation is lazy (see draw), so an unopened/empty image owns no GL ID.
        if (m_image_texture && glGetString(GL_VERSION))
            glDeleteTextures(1, &m_image_texture);
    }

    void update_texture(const T * data) {
        if (!data || !data->data() || data->width() == 0 || data->height() == 0)
            return;

        GLenum imageType;
        GLenum imageType8;
        if (data->channels() == 1) {
            imageType = GL_LUMINANCE;
            imageType8 = GL_LUMINANCE8;
        } else if (data->channels() == 3) {
            imageType = GL_RGB;
            imageType8 = GL_RGB8;
        } else if (data->channels() == 4) {
            imageType = GL_RGBA;
            imageType8 = GL_RGBA8;
        } else {
            return;
        }

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        const void* pixels = data->data();
        m_display_buffer.clear();

        const auto packedRow = static_cast<std::size_t>(data->width()) * data->channels() * data->depth();
        const auto stride = data->rowStrideBytes();

        auto normalizeFloat = [&](auto tag) {
            using Scalar = decltype(tag);
            const std::size_t count = static_cast<std::size_t>(data->width()) * data->height();
            double lo = std::numeric_limits<double>::infinity();
            double hi = -std::numeric_limits<double>::infinity();
            for (unsigned y = 0; y < data->height(); ++y) {
                const auto* row = reinterpret_cast<const Scalar*>(
                    data->data() + static_cast<std::size_t>(y) * stride);
                for (unsigned x = 0; x < data->width(); ++x) {
                    const double v = static_cast<double>(row[x]);
                    if constexpr (std::is_floating_point_v<Scalar>) {
                        if (!std::isfinite(v)) continue;
                    }
                    lo = std::min(lo, v);
                    hi = std::max(hi, v);
                }
            }
            m_display_buffer.assign(count, 0u);
            if (!std::isfinite(lo) || !std::isfinite(hi))
                return;
            if (hi <= lo) {
                if (hi != 0.0)
                    std::fill(m_display_buffer.begin(), m_display_buffer.end(), 255u);
                return;
            }
            const double scale = 255.0 / (hi - lo);
            std::size_t out = 0;
            for (unsigned y = 0; y < data->height(); ++y) {
                const auto* row = reinterpret_cast<const Scalar*>(
                    data->data() + static_cast<std::size_t>(y) * stride);
                for (unsigned x = 0; x < data->width(); ++x, ++out) {
                    const double raw = static_cast<double>(row[x]);
                    if constexpr (std::is_floating_point_v<Scalar>) {
                        if (!std::isfinite(raw)) continue;
                    }
                    const double v = std::clamp((raw - lo) * scale, 0.0, 255.0);
                    m_display_buffer[out] = static_cast<unsigned char>(v + 0.5);
                }
            }
        };

        if (data->channels() == 1) {
            switch (data->pixelType()) {
            case PixelType::Float32: normalizeFloat(float{}); pixels = m_display_buffer.data(); break;
            case PixelType::Float64: normalizeFloat(double{}); pixels = m_display_buffer.data(); break;
            case PixelType::UInt16: normalizeFloat(std::uint16_t{}); pixels = m_display_buffer.data(); break;
            case PixelType::Unknown:
                if (data->depth() == sizeof(float)) {
                    normalizeFloat(float{}); pixels = m_display_buffer.data();
                } else if (data->depth() == sizeof(std::uint16_t)) {
                    normalizeFloat(std::uint16_t{}); pixels = m_display_buffer.data();
                }
                break;
            default:
                break;
            }
        }

#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
        if (pixels == data->data() && data->depth() != 0 && data->channels() != 0 &&
            stride >= packedRow && stride % (data->channels() * data->depth()) == 0) {
            glPixelStorei(GL_UNPACK_ROW_LENGTH,
                          static_cast<GLint>(stride / (data->channels() * data->depth())));
        } else {
            glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
        }
#endif

        glTexImage2D(GL_TEXTURE_2D, 0, imageType8,
                     data->width(), data->height(), 0,
                     imageType, GL_UNSIGNED_BYTE, pixels);

#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif
    }

    void draw(float width, float height) override {
        const T * data = this->getValue();
        if (!data) {
            drawEmpty(width, height, "No image data");
            return;
        }

        if (data->empty() || data->data() == nullptr) {
            drawEmpty(width, height, "No image");
            return;
        }

        if (height < 0.0f)
            height = width / static_cast<float>(data->width()) * data->height();

        if (isAllZero(data)) {
            drawEmpty(width, height, "Image is all zero", data->width(), data->height());
            return;
        }

        // The editor can instantiate image widgets before its OpenGL window
        // is current. Never allocate or upload GL textures in the constructor,
        // and do not attempt it for empty/invalid image data.
        if (!glGetString(GL_VERSION)) {
            drawEmpty(width, height, "OpenGL context unavailable");
            return;
        }
        if (!m_image_texture) {
            glGenTextures(1, &m_image_texture);
            if (!m_image_texture) {
                drawEmpty(width, height, "Cannot create GL texture");
                return;
            }
        }

        if(m_lastNumberOfModification != this->m_data->getNbModification()) {
            glBindTexture(GL_TEXTURE_2D, m_image_texture);
            update_texture(data);
            m_lastNumberOfModification = this->m_data->getNbModification();
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        ImGui::Image((intptr_t)m_image_texture, ImVec2(width, height));
    }

private:
    static bool isAllZero(const T* data) {
        if (!data || !data->data() || data->buffersize() == 0)
            return true;
        const std::size_t rowBytes = data->packedRowBytes();
        for (unsigned z = 0; z < data->volumeDepth(); ++z) {
            const auto* slice = data->data() + static_cast<std::size_t>(z) * data->sliceStrideBytes();
            for (unsigned y = 0; y < data->height(); ++y) {
                const auto* row = slice + static_cast<std::size_t>(y) * data->rowStrideBytes();
                if (std::any_of(row, row + rowBytes, [](unsigned char v) { return v != 0u; }))
                    return false;
            }
        }
        return true;
    }

    void drawEmpty(float width, float height, const char* message,
                   unsigned imageWidth = 0, unsigned imageHeight = 0) const {
        if (height < 0.0f)
            height = std::max(80.0f, width * 0.6f);
        height = std::max(height, 60.0f);

        const ImVec2 p0 = ImGui::GetCursorScreenPos();
        const ImVec2 p1(p0.x + width, p0.y + height);
        ImDrawList* draw = ImGui::GetWindowDrawList();
        const ImU32 fg = ImGui::GetColorU32(ImGuiCol_TextDisabled);
        const ImU32 border = ImGui::GetColorU32(ImGuiCol_Border);
        const ImU32 bg = ImGui::GetColorU32(ImGuiCol_FrameBg);

        draw->AddRectFilled(p0, p1, bg, 4.0f);
        draw->AddRect(p0, p1, border, 4.0f);

        // Small dependency-free "image" pictogram: frame, sun and mountains.
        const float iconW = std::min(42.0f, width * 0.25f);
        const float iconH = iconW * 0.72f;
        const ImVec2 ic0(p0.x + 0.5f * (width - iconW), p0.y + height * 0.28f - iconH * 0.5f);
        const ImVec2 ic1(ic0.x + iconW, ic0.y + iconH);
        draw->AddRect(ic0, ic1, fg, 2.0f, 0, 1.5f);
        draw->AddCircle(ImVec2(ic0.x + iconW * 0.72f, ic0.y + iconH * 0.28f), iconW * 0.07f, fg, 12, 1.5f);
        draw->AddLine(ImVec2(ic0.x + iconW * 0.08f, ic1.y - iconH * 0.12f),
                      ImVec2(ic0.x + iconW * 0.38f, ic0.y + iconH * 0.52f), fg, 1.5f);
        draw->AddLine(ImVec2(ic0.x + iconW * 0.38f, ic0.y + iconH * 0.52f),
                      ImVec2(ic0.x + iconW * 0.55f, ic1.y - iconH * 0.18f), fg, 1.5f);
        draw->AddLine(ImVec2(ic0.x + iconW * 0.55f, ic1.y - iconH * 0.18f),
                      ImVec2(ic0.x + iconW * 0.70f, ic0.y + iconH * 0.62f), fg, 1.5f);
        draw->AddLine(ImVec2(ic0.x + iconW * 0.70f, ic0.y + iconH * 0.62f),
                      ImVec2(ic1.x - iconW * 0.06f, ic1.y - iconH * 0.12f), fg, 1.5f);

        ImVec2 textSize = ImGui::CalcTextSize(message);
        draw->AddText(ImVec2(p0.x + (width - textSize.x) * 0.5f,
                             p0.y + height * 0.62f), fg, message);

        if (imageWidth || imageHeight) {
            char dims[64];
            std::snprintf(dims, sizeof(dims), "%u x %u", imageWidth, imageHeight);
            const ImVec2 dimsSize = ImGui::CalcTextSize(dims);
            draw->AddText(ImVec2(p0.x + (width - dimsSize.x) * 0.5f,
                                 p0.y + height * 0.62f + textSize.y + 4.0f), fg, dims);
        }

        ImGui::Dummy(ImVec2(width, height));
    }

    long m_lastNumberOfModification;
    GLuint m_image_texture = 0;
    std::vector<unsigned char> m_display_buffer;
};

} // namespace assist::image
