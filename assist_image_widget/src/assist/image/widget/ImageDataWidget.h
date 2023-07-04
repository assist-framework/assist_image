#pragma once

#include <assist/core/visual/imgui.h>
#include <assist/core/visual/widget/WidgetData.h>
#include <assist/image/data/ImageData.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>

namespace assist::image {

template < class T>
class ImageDataWidget : public visual::TWidgetData<T> {
public:

    typedef visual::TWidgetData<T> Inherit;
    typedef typename Inherit::DATA DATA;

    ImageDataWidget(typename DATA::WPtr p)
    : Inherit(p)
    , m_lastNumberOfModification(-1) {
		glGenTextures(1, &m_image_texture);
	}

    void internal_draw(DATA * data, float width, float height) override {
        if(m_lastNumberOfModification != data->getNumberOfModification())
		{
			if (height < 0.0)
            height = width / ((float) data->getValue().width()) * data->getValue().height();

            if (data->getValue().empty()) return;
            if (data->getValue().data() == NULL)
				return;

			GLenum imageType;
			GLenum imageType8;
            if (data->getValue().channels() == 1)
			{
				imageType = GL_LUMINANCE;
				imageType8 = GL_LUMINANCE8;
			}
            else if (data->getValue().channels() == 3)
			{
				imageType = GL_RGB;
				imageType8 = GL_RGB8;
			}
            else if (data->getValue().channels() == 4)
			{
				imageType = GL_RGBA;
				imageType8 = GL_RGBA8;
			}
			else
			{
				std::cout << "\033[1;31m Number of channels not supported !\033[0m\n" << std::endl;
				return;
			}

			// Create a OpenGL texture identifier
			glBindTexture(GL_TEXTURE_2D, m_image_texture);

			// Setup filtering parameters for display
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
			glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // This is required on WebGL for non power-of-two textures
	//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Same




			// Upload pixels into texture
	#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
            glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint) data->getValue().width());
            glPixelStorei(GL_UNPACK_IMAGE_HEIGHT, (GLint) data->getValue().height());
	#endif
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1),

                    glTexImage2D(GL_TEXTURE_2D, 0, imageType8, data->getValue().width(), data->getValue().height(), 0,
                                 imageType, GL_UNSIGNED_BYTE, data->getValue().data());
			glBindTexture(GL_TEXTURE_2D, 0);

            m_lastNumberOfModification = data->getNumberOfModification();
		}

		ImGui::Image((void*)(intptr_t)m_image_texture, ImVec2(width, height));


	}

private:
    long m_lastNumberOfModification;
	GLuint m_image_texture;
};



}
