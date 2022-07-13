#pragma once

#define GL_GLEXT_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <GL/glext.h>
#include <assert.h>

#include <ros2/image/BufferImageData.h>
#include <ros2/flow/data/DataCallback.h>
#include <ros2/flow/BaseObject.h>
#include <ros2/flow/qt/QTScheduler.h>

namespace ros2::image::gl {

class QtGLImageRendering : public flow::BaseObject {
public:

    Data<unsigned> d_scheduler;
    Data< image::ImageData > d_image;

    flow::DataCallback c_scheduler;

    QtGLImageRendering()
    : d_scheduler(initData(&d_scheduler, "scheduler", "Scheduler"))
    , d_image(initData(&d_image, "image", "Image loaded")) {

        d_scheduler.setOption(flow::DataOption::IN);

        c_scheduler.addInput(&d_scheduler);
        c_scheduler.addCallback([=]() { display(); });

//        glutInitWindowSize(800, 600);
//        glutCreateWindow("glut buffer");
//        glutHideWindow();
    }

    void display(void) {
        flow::qt::QtScheduler::qt_execute_async([=]() {
            if (glGetGraphicsResetStatus() != GL_NO_ERROR) {
                serr << "Error with openGL context" << sendl;
                return;
            }

            glFlush();

            BufferImageData & buffer = d_image.beginEdit()->get<BufferImageData>();

            GLint viewport[4];
            glGetIntegerv( GL_VIEWPORT, viewport );

            unsigned width = viewport[2];
            unsigned height = viewport[3]; //*/

            buffer.m_width = width;
            buffer.m_height = height;
            buffer.m_channel = 3;
            buffer.m_data.resize(width*height*3);
            //use fast 4-byte alignment (default anyway) if possible
            glPixelStorei(GL_PACK_ALIGNMENT, 1);
            glReadPixels(0,0, width, height, GL_RGB, GL_UNSIGNED_BYTE,buffer.m_data.data());

            d_image.endEdit();
        });
    }

};

}
