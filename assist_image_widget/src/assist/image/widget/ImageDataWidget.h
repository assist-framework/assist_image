#pragma once

#include <assist/visual/imgui.h>
#include <assist/visual/widget/WidgetData.h>
#include <assist/image/data/ImageData.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>

namespace assist::image {

template <class T>
class ImageDataWidget : public visual::WidgetData<T> {
public:

    ImageDataWidget(core::BaseDataContainer::WPtr d)
    : visual::WidgetData<T>(d)
    , m_lastNumberOfModification(-1) {
		glGenTextures(1, &m_image_texture);
	}

    virtual ~ImageDataWidget() {
        glDeleteTextures(1,&m_image_texture);
    }

    void update_texture(const T * data) {
        GLenum imageType;
        GLenum imageType8;
        if (data->channels() == 1)
        {
            imageType = GL_LUMINANCE;
            imageType8 = GL_LUMINANCE8;
        }
        else if (data->channels() == 3)
        {
            imageType = GL_RGB;
            imageType8 = GL_RGB8;
        }
        else if (data->channels() == 4)
        {
            imageType = GL_RGBA;
            imageType8 = GL_RGBA8;
        }
        else
        {
            std::cout << "\033[1;31m Number of channels not supported !\033[0m\n" << std::endl;
            return;
        }

        // Setup filtering parameters for display
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // This is required on WebGL for non power-of-two textures
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Same

        // Upload pixels into texture
#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
        glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint) data->width());
        glPixelStorei(GL_UNPACK_IMAGE_HEIGHT, (GLint) data->height());
#endif
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1),

        glTexImage2D(GL_TEXTURE_2D, 0, imageType8, data->width(), data->height(), 0,
                     imageType, GL_UNSIGNED_BYTE, data->data());


    }

    void draw(float width, float height) override {
        auto d = this->m_data.lock();
        if (!d) return;

        const T * data = this->getValue();
        if (!data) return;

        if (data->empty()) return;
        if (data->data() == NULL) return;

        if (height < 0.0)
            height = width / ((float) data->width()) * data->height();

        if(m_lastNumberOfModification != d->getNumberOfModification()) {
            // Create a OpenGL texture identifier
            glBindTexture(GL_TEXTURE_2D, m_image_texture);
            update_texture(data);
            m_lastNumberOfModification = d->getNumberOfModification();
            glBindTexture(GL_TEXTURE_2D, 0);
        }

        ImGui::Image((void*)(intptr_t)m_image_texture, ImVec2(width, height));
	}

private:
    long m_lastNumberOfModification;
	GLuint m_image_texture;
};



}
