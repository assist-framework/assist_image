#pragma once

#include <ros2/flow/visual/WidgetData.h>
#include <ros2/image/ImageData.h>
#include <GLFW/glfw3.h>

namespace ros2::flow::visual {

template < class T>
class ImageDataWidget : public WidgetData {
public:

    ImageDataWidget(BaseDataContainer  * p) { m_data = dynamic_cast<flow::DataNode<T> *>(p);}

    void draw(float width, float height) override {

        if(height < 0.0)
            height = width/((float)m_data->getValue().width())*m_data->getValue().height();

		if(m_data->getValue().empty()) return;
        const unsigned char* image_data = m_data->getValue().data();
        if (image_data == NULL)
            return;

        GLenum imageType;
        GLenum imageType8;
        if(m_data->getValue().channels() == 1)
        {
            imageType = GL_LUMINANCE;
            imageType8 = GL_LUMINANCE8;
        }
        else if (m_data->getValue().channels() == 3)
        {
            imageType = GL_RGB;
            imageType8 = GL_RGB8;
        }
        else if (m_data->getValue().channels() == 4)
        {
            imageType = GL_RGBA;
            imageType8 = GL_RGBA8;
        }
        else
        {
            std::cout<<"\033[1;31m Number of channels not supported !\033[0m\n"<<std::endl;
            return;
        }

        // Create a OpenGL texture identifier
        GLuint image_texture;
        glGenTextures(1, &image_texture);
        glBindTexture(GL_TEXTURE_2D, image_texture);

        // Setup filtering parameters for display
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // This is required on WebGL for non power-of-two textures
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Same




        // Upload pixels into texture
#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
#endif
		glPixelStorei(GL_UNPACK_ALIGNMENT, m_data->getValue().channels()),


        glTexImage2D(GL_TEXTURE_2D, 0, imageType8, m_data->getValue().width(), m_data->getValue().height(), 0, imageType, GL_UNSIGNED_BYTE, image_data);

        ImGui::Image((void*)(intptr_t)image_texture, ImVec2(width, height));

    }

private:
    flow::DataNode<T> * m_data;
};



}
