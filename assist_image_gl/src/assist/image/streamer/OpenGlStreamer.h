#pragma once

#include <stdio.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/image/data/ImageData.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/gl/visual/VisualFactory.h>
#include <assist/core/Context.h>
#include <assist/image/utils/ProjectionMatrixCamera.h>
#include <vector>

namespace assist::image::streamer {

/**
 * \class OpenGlStreamer
 * Streams OpenGL view to cv::Mat images.
 */
class OpenGlStreamer
    : public core::SimpleTaskNode
    , public core::TaskRequirement<>
    , public core::TaskInput<core::TaskInput_OnSignal<TaskEvent_Any>>
{
public:
    Params<Vec2u> d_resolution;
    Params<unsigned> d_cameraId;
    Params<double> d_zNear, d_zFar;
    DataOut<BufferImageData> d_image;
    Params<bool> d_flip;

    OpenGlStreamer()
        : core::TaskInput_OnSignal<TaskEvent_Any>("signal")
        , d_resolution(_init(Vec2u(800,600), "resolution", "Resolution of the output image"))
        , d_cameraId(_init((unsigned)0, "cameraId", "Index of the camera to render"))
        , d_zNear(_init(1.0, "zNear", "Near plane distance for OpenGL rendering"))
        , d_zFar(_init(1000.0, "zFar", "Far plane distance for OpenGL rendering"))
        , d_image(_init("image", "Rendered image output"))
        , d_flip(_init(false, "flip", "Flip the output image vertically"))
    {
        core::TaskInput_OnSignal<TaskEvent_Any>::setSignalName("scheduler");
        m_initialized = false;
        m_framebuffer = 0;
        m_texture = 0;
        m_depthrenderbuffer = 0;
    }

    void update() {
        if (!m_initialized) initOpenglContext();
        draw();
    }

protected:
    void on_signal(TaskEvent_Any *) override {
        update();
    }

private:
    void initOpenglContext() {
        if (m_framebuffer) glDeleteFramebuffers(1, &m_framebuffer);
        if (m_texture) glDeleteTextures(1, &m_texture);
        if (m_depthrenderbuffer) glDeleteTextures(1, &m_texture);

        glGenFramebuffers(1, &m_framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);

        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D, m_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB ,  d_resolution.getValue()[0], d_resolution.getValue()[1], 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);

        glGenRenderbuffers(1, &m_depthrenderbuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, m_depthrenderbuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, d_resolution.getValue()[0], d_resolution.getValue()[1]);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthrenderbuffer);

        glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, m_texture, 0);
        GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
        glDrawBuffers(1, DrawBuffers);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "Error: Framebuffer is not complete" << std::endl;
            return;
        }

        m_initialized = true;
        glBindFramebuffer(GL_FRAMEBUFFER,0);
    }

    void draw() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glBindTexture(GL_TEXTURE_2D, m_texture);

        glViewport(0, 0, d_resolution.getValue()[0], d_resolution.getValue()[1]);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

        glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        auto ctx = gl::GLContext::getGlContext();
        if (d_cameraId.getValue() < ctx->getAvailCamera().size()) {
            auto it = ctx->getAvailCamera().cbegin();
            for (unsigned i = 0; i < d_cameraId.getValue(); i++) it++;
            (*it)->renderCamera(d_resolution.getValue()[0], d_resolution.getValue()[1]);
        }

        gl::GLContext::getGlContext()->draw(&m_display_flag);

        glFlush();
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        auto & image = d_image.beginEdit();
        image.resize(d_resolution.getValue()[0], d_resolution.getValue()[1]);
        glGetTextureImage(m_texture, 0, GL_RGB, GL_UNSIGNED_BYTE, image.buffersize(), image.data());

        if (d_flip.getValue()) {
            unsigned char * data = image.dataVector().data();
            unsigned length = d_resolution.getValue()[0]*image.channels();
            for (unsigned j=0;j<d_resolution.getValue()[1]/2;j++) {
                if (j>=d_resolution.getValue()[1]-j-1) continue;
                unsigned char * line_up = data + j*length;
                unsigned char * line_down = data + (d_resolution.getValue()[1]-j-1)*length;
                for (unsigned i=0;i<d_resolution.getValue()[0];i++) {
                    for (unsigned c=0;c<image.channels();c++) {
                        unsigned id_line = i*image.channels() + c;
                        char s = line_up[id_line];
                        line_up[id_line] = line_down[id_line];
                        line_down[id_line] = s;
                    }
                }
            }
        }

        d_image.endEdit();
    }

    GLuint m_framebuffer = 0;
    GLuint m_texture = 0;
    GLuint m_depthrenderbuffer = 0;
    bool m_initialized = false;
    gl::DisplayFlag m_display_flag;

    Mat3x3d cvK;
    Vector3 Pcam;
    Mat3x3d Rcam;
};

} // namespace assist::image::streamer
