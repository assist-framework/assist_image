#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/visual/OpenglFactory.h>
#include <GL/glew.h>
#include <GL/gl.h>

#define TEXTURE_UNASSIGNED ((unsigned)-1)

namespace assist::image::utils {

class TextureRendering : public core::AssistNode
{
public:
    core::DataLinkIn<BaseImageData> d_inputImage;
    core::DataLinkIn<image::CornersData> d_corners;
    core::Params<bool> d_bgr;
    core::Params<bool> d_flipImage;

    TextureRendering()
        : d_inputImage(_init("inputImage", "Input image to render"))
        , d_corners(_init("corners", "Corners defining the image position"))
        , d_bgr(_init(false, "bgr", "Use BGR channel order for channels 3 and 4"))
        , d_flipImage(_init(false, "flipImage", "Flip the image vertically"))
    {}
};


class TextureRenderingGL : public assist::gl::VisualModel<TextureRendering> {
public:
    Params<bool> d_activated;
    Params<Vector4> d_drawcolor;

    TextureRenderingGL(TextureRendering * r)
    : assist::gl::VisualModel<TextureRendering>(r)
    , d_activated(_init(true, "activated", "If true, draw image on screen"))
    , d_drawcolor(_init(Vector4(1.0f, 1.0f, 1.0f, 1.0f), "drawcolor", "this"))

    {
        m_textureImage = 0;
        m_width = 0;
        m_height = 0;
        m_channel = 0;
        m_nmodifs = 0;
    }

    virtual ~TextureRenderingGL() {
        if (m_textureImage) glDeleteTextures(1, &m_textureImage);
        m_textureImage = 0;
    }

    void computeBBox(assist::gl::BoundingBox & bbox) override {
        if (!d_activated.getValue()) return;
        if (!getThis()->d_corners.isConnected()) return;

        const Vector3 & C = getThis()->d_corners.getValue().getP00();
        const Vector3 & X = getThis()->d_corners.getValue().getX();
        const Vector3 & Y = getThis()->d_corners.getValue().getY();

        bbox.include(C);
        bbox.include(C+X);
        bbox.include(C+X+Y);
        bbox.include(C+Y);
    }

    bool isDirty() {
        const auto & image = getThis()->d_inputImage.getValue();
        return m_textureImage == 0 ||
               getThis()->d_inputImage.getNbModification() != m_nmodifs ||
               image.width() != m_width ||
               image.height() != m_height ||
               image.channels() != m_channel;
    }

    void draw(gl::VisualFlags * ) override {
        if (!d_activated.getValue()) return;
        if (!getThis()->d_inputImage.isConnected()) return;
        if (!getThis()->d_corners.isConnected()) return;

        const Vector3 & p1 = getThis()->d_flipImage.getValue() ? getThis()->d_corners.getValue().getP0Y() : getThis()->d_corners.getValue().getP00();
        const Vector3 & p2 = getThis()->d_flipImage.getValue() ? getThis()->d_corners.getValue().getP00() : getThis()->d_corners.getValue().getP0Y();
        const Vector3 & p3 = getThis()->d_flipImage.getValue() ? getThis()->d_corners.getValue().getPX0() : getThis()->d_corners.getValue().getPXY();
        const Vector3 & p4 = getThis()->d_flipImage.getValue() ? getThis()->d_corners.getValue().getPXY() : getThis()->d_corners.getValue().getPX0();

        glDisable(GL_LIGHTING);

        // glColor4f(1, 1, 1, 1);

        if (isDirty()) updateTexture();

        if (m_textureImage)
        {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glEnable(GL_TEXTURE_2D);
            glBindTexture(GL_TEXTURE_2D, m_textureImage);
            glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
        }

        glColor4f(d_drawcolor.getValue()[0], d_drawcolor.getValue()[1], d_drawcolor.getValue()[2], d_drawcolor.getValue()[3]);

        glBegin(GL_QUADS);
        glTexCoord2f(0, 0);
        glVertex3dv(p1.data());
        glTexCoord2f(0, 1);
        glVertex3dv(p2.data());
        glTexCoord2f(1, 1);
        glVertex3dv(p3.data());
        glTexCoord2f(1, 0);
        glVertex3dv(p4.data());
        glEnd();

        glBindTexture(GL_TEXTURE_2D, 0);
        glDisable(GL_TEXTURE_2D);
        glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    }


    void updateTexture() {
        const auto & image = getThis()->d_inputImage.getValue();
        m_nmodifs = getThis()->d_inputImage.getNbModification();

        if (m_width != image.width() ||
            m_height != image.height() ||
            m_channel != image.channels()) {

            if (m_textureImage) {
                glDeleteTextures(1, &m_textureImage);
                m_textureImage = 0;
            }
        }

        m_width = image.width();
        m_height = image.height();
        m_channel = image.channels();
        if (m_width == 0 || m_height == 0 || m_channel == 0) return;


        if (m_textureImage == 0) glGenTextures(1, &m_textureImage);

        glBindTexture(GL_TEXTURE_2D, m_textureImage);

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Set texture clamping method
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP);

        // use fast 4-byte alignment (default anyway) if possible
        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // set length of one complete row in data (doesn't need to equal image.cols)
//        glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint)(img.step / img.elemSize()));

        if (image.channels() == 1)
        {
            glTexImage2D(GL_TEXTURE_2D,       // Type of texture
                         0,                   // Pyramid level (for mip-mapping) - 0 is the top level
                         GL_LUMINANCE,        // Internal colour format to convert to
                         image.width(),            // Image width  i.e. 640 for Kinect in standard mode
                         image.height(),            // Image height i.e. 480 for Kinect in standard mode
                         0,                   // Border width in pixels (can either be 1 or 0)
                         GL_LUMINANCE,        // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                         GL_UNSIGNED_BYTE,    // Image data type
                         image.data());  // The actual image data itself
        }
        else if (image.channels() == 3)
        {
            if (getThis()->d_bgr.getValue()) {
                glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                             0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                             GL_RGB,            // Internal colour format to convert to
                             image.width(),          // Image width  i.e. 640 for Kinect in standard mode
                             image.height(),          // Image height i.e. 480 for Kinect in standard mode
                             0,                 // Border width in pixels (can either be 1 or 0)
                             GL_BGR,            // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                             GL_UNSIGNED_BYTE,  // Image data type
                             image.data());        // The actual image data itself
            } else {
                glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                             0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                             GL_RGB,            // Internal colour format to convert to
                             image.width(),          // Image width  i.e. 640 for Kinect in standard mode
                             image.height(),          // Image height i.e. 480 for Kinect in standard mode
                             0,                 // Border width in pixels (can either be 1 or 0)
                             GL_RGB,            // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                             GL_UNSIGNED_BYTE,  // Image data type
                             image.data());        // The actual image data itself
            }
        }
        else if (image.channels() == 4)
        {
            if (getThis()->d_bgr.getValue()) {
                glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                             0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                             GL_RGBA,           // Internal colour format to convert to
                             image.width(),          // Image width  i.e. 640 for Kinect in standard mode
                             image.height(),          // Image height i.e. 480 for Kinect in standard mode
                             0,                 // Border width in pixels (can either be 1 or 0)
                             GL_BGRA,           // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                             GL_UNSIGNED_BYTE,  // Image data type
                             image.data());        // The actual image data itself
            } else {
                glTexImage2D(GL_TEXTURE_2D,     // Type of texture
                             0,                 // Pyramid level (for mip-mapping) - 0 is the top level
                             GL_RGBA,           // Internal colour format to convert to
                             image.width(),          // Image width  i.e. 640 for Kinect in standard mode
                             image.height(),          // Image height i.e. 480 for Kinect in standard mode
                             0,                 // Border width in pixels (can either be 1 or 0)
                             GL_RGBA,           // Input image format (i.e. GL_RGB, GL_RGBA, GL_BGR etc.)
                             GL_UNSIGNED_BYTE,  // Image data type
                             image.data());        // The actual image data itself
            }
        }

        // GLenum format = GL_RED;
        // GLenum internalFormat = GL_R8;
        // GLenum type = GL_UNSIGNED_BYTE;

        // //
        // // CHANNELS
        // //

        // switch (image.channels())
        // {
        // case 1:
        //     format = GL_RED;
        //     break;

        // case 3:
        //     format = getThis()->d_bgr.getValue() ? GL_BGR : GL_RGB;
        //     break;

        // case 4:
        //     format = getThis()->d_bgr.getValue() ? GL_BGRA : GL_RGBA;
        //     break;

        // default:
        //     std::cerr << "[TextureRenderingGL] Unsupported channel count: "
        //               << image.channels() << std::endl;
        //     return;
        // }

        // //
        // // DEPTH / PIXEL TYPE
        // //

        // switch (image.depth())
        // {
        // case 1:
        //     type = GL_UNSIGNED_BYTE;

        //     if (image.channels() == 1) internalFormat = GL_R8;
        //     if (image.channels() == 3) internalFormat = GL_RGB8;
        //     if (image.channels() == 4) internalFormat = GL_RGBA8;
        //     break;

        // case 4:
        //     type = GL_FLOAT;

        //     if (image.channels() == 1) internalFormat = GL_R32F;
        //     if (image.channels() == 3) internalFormat = GL_RGB32F;
        //     if (image.channels() == 4) internalFormat = GL_RGBA32F;
        //     break;

        // default:
        //     std::cerr << "[TextureRenderingGL] Unsupported depth: "
        //               << image.depth() << std::endl;
        //     return;
        // }

        // //
        // // UPLOAD
        // //

        // glTexImage2D(
        //     GL_TEXTURE_2D,
        //     0,
        //     internalFormat,
        //     image.width(),
        //     image.height(),
        //     0,
        //     format,
        //     type,
        //     image.data()
        //     );

        glGenerateMipmap(GL_TEXTURE_2D);

//        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
    }

private:
    unsigned m_textureImage;
    unsigned m_width;
    unsigned m_height;
    unsigned m_channel;
    unsigned m_nmodifs;
};

}


