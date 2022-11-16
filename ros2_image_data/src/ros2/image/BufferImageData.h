//#pragma once
//
//#include <ros2/image/ImageData.h>
//#include <vector>
//
//namespace ros2::image {
//
//struct BufferImageData {
//    std::vector<unsigned char> m_data;
//    unsigned m_width;
//    unsigned m_height;
//    unsigned m_channel;
//    unsigned m_depth;
//};
//
//template<>
//class TInternalImageData<BufferImageData> : public image::InternalImageData {
//public:
//
//    typedef BufferImageData T;
//
//    typedef std::shared_ptr<TInternalImageData<BufferImageData> > SPtr;
//
//    TInternalImageData() {}
//
//    TInternalImageData(InternalImageData::SPtr d) {
//        m_opengl.m_width = d->width();
//        m_opengl.m_height = d->height();
//        m_opengl.m_channel = d->channels();
//        m_opengl.m_depth = d->depth();
//
//        if(d->empty()) return;
//        unsigned nbuchar = m_opengl.m_width*m_opengl.m_height*m_opengl.m_channel*m_opengl.m_depth;
//        m_opengl.m_data.resize(nbuchar);
//
//        memcpy(m_opengl.m_data.data(), d->data(), nbuchar*sizeof(unsigned char));
//    }
//
//
//    unsigned width() const override { return m_opengl.m_width; }
//
//    unsigned height() const override { return m_opengl.m_height; }
//
//    unsigned channels() const override { return m_opengl.m_channel; }
//
//    unsigned depth() const override { return m_opengl.m_depth; }
//
//    const unsigned char * data() const override { return m_opengl.m_data.data(); }
//
//    const T & cget() const { return m_opengl; }
//
//    T & get() { return m_opengl; }
//
//    InternalImageData::SPtr copy() const override {
//        TInternalImageData<BufferImageData> * img = new TInternalImageData<BufferImageData>();
//        img->m_opengl = m_opengl;
//        return InternalImageData::SPtr(img);
//    }
//
//private:
//    T m_opengl;
//};
//
//}
