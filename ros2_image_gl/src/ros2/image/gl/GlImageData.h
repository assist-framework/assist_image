#pragma once

#define GL_GLEXT_PROTOTYPES 1
#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>
#include <GL/glext.h>

#include <ros2/image/ImageData.h>

namespace ros2::image {

struct OpenGLBuffer {
    std::vector<unsigned char> m_data;
    unsigned m_width;
    unsigned m_height;
    unsigned m_channel;
};

template<>
class TInternalImageData<OpenGLBuffer> : public image::InternalImageData {
public:

    typedef OpenGLBuffer T;

    typedef std::shared_ptr<TInternalImageData<OpenGLBuffer> > SPtr;

    TInternalImageData(InternalImageData::SPtr d) {
        m_opengl.m_width = d->width();
        m_opengl.m_height = d->height();
        m_opengl.m_channel = 3;

        unsigned nbuchar = m_opengl.m_width*m_opengl.m_height*m_opengl.m_channel;
        m_opengl.m_data.resize(nbuchar);

        memcpy(m_opengl.m_data.data(), d->data(), nbuchar*sizeof(unsigned char));
    }

    unsigned width() const override { return m_opengl.m_width; }

    unsigned height() const override { return m_opengl.m_height; }

    unsigned spectrum() const override { return m_opengl.m_channel; }

    const unsigned char * data() const override { return m_opengl.m_data.data(); }

    const T & cget() const { return m_opengl; }

    T & get() { return m_opengl; }

private:
    T m_opengl;
};

}
