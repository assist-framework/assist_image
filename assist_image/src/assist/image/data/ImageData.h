#pragma once

#include <memory>
#include <vector>
#include <cstring>
#include <assist/core/model/DataNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/Vec.h>
#include <time.h>

namespace assist::image {

class BaseImageData {
public:
    virtual unsigned width() const = 0;

    virtual unsigned height() const = 0;

    virtual unsigned channels() const = 0;

    virtual unsigned depth() const = 0;

    virtual unsigned char * data() = 0;

    virtual const unsigned char * data() const = 0;

//    virtual unsigned char * operator[](unsigned i) {
//        return data() + i*width()*height()*channels();
//    }

//    virtual const unsigned char * data() const {
//        return (const unsigned char *) this->data();
//    }

//    virtual const unsigned char * operator[](unsigned i) const {
//        return data() + i*width()*height()*channels();
//    }

    virtual bool empty() const {
        return width()*height()*channels() == 0;
    }

    friend inline std::istream& operator >> ( std::istream& in, BaseImageData & ) { return in; }

    friend inline std::ostream& operator << (std::ostream& out, const BaseImageData &) { return out; }
};

class BufferImageData : public BaseImageData  {
public:

    BufferImageData()
    : m_width(0), m_height(0), m_channel(3), m_depth(1)
    {
//        resize(800,600,3,1);

//        std::srand(time(NULL));
//        for(unsigned i=0; i<m_data.size(); i++) {
//            m_data[i] = std::rand();
//        }
    }

    BufferImageData(unsigned width,unsigned height,unsigned channel,unsigned depth,std::vector<unsigned char> & data) {
        copyFrom(width,height,channel,depth,data.data());
    }

    BufferImageData(unsigned width,unsigned height,unsigned channel,unsigned depth,unsigned char * data)
    {
        copyFrom(width,height,channel,depth,data);
    }

    BufferImageData(const BufferImageData & in) {
        copyFrom(in.width(),in.height(),in.channels(),in.depth(),in.data());
    }

    void copyFrom(unsigned width,unsigned height,unsigned channel,unsigned depth,const unsigned char *  data ) {
        resize(width,height,channel,depth);
        std::cout << "COPY FROM = " << m_data.size() << std::endl;
        if (m_data.size())
            memcpy(m_data.data(), data, m_data.size()*sizeof(unsigned char));
	}

    inline void resize(unsigned w,unsigned h,unsigned c = 3,unsigned d = 1) {
        m_width = w;
        m_height = h;
        m_channel = c;
        m_depth = d;

        unsigned nbuchar = m_width*m_height*m_channel*m_depth;
        m_data.resize(nbuchar);
    }

    const unsigned char * data() const override {
        return (const unsigned char *) m_data.data();
    }

    const unsigned char * operator[](unsigned i) const {
        return data() + i*width()*height()*channels();
    }

    unsigned width() const override { return m_width; }

    unsigned height() const override { return m_height; }

    unsigned channels() const override { return m_channel; }

    unsigned depth() const override { return m_depth; }

    unsigned char * data() override { return m_data.data(); }

    inline std::vector<unsigned char> & dataVector() { return m_data; }

    inline BufferImageData& operator = (const BufferImageData& in)
    {
        m_width=in.m_width;
        m_height=in.m_height;
        m_channel=in.m_channel;
        m_depth=in.m_depth;
		m_data=in.m_data;
        return *this;
    }

    inline BufferImageData& operator = (const BaseImageData& in)
    {
		copyFrom(in.width(),in.height(),in.channels(),in.depth(),in.data());
		return *this;
    }

	inline std::istream& operator >> ( std::istream& in)
	{
		return in;
	}

	inline std::ostream& operator << (std::ostream& out)
	{
		return out;
	}
//
//    friend inline std::istream& operator >> ( std::istream& in, BufferImageData & dataImage )
//    {
//        in >> dataImage.m_width;
//        in >> dataImage.m_height;
//        in >> dataImage.m_channel;
//        in >> dataImage.m_depth;
//		unsigned char space;
//        in >> space;
//
//        unsigned nbuchar = dataImage.m_width*dataImage.m_height*dataImage.m_channel*dataImage.m_depth;
//
//        dataImage.m_data.resize(nbuchar);
//
//        for(unsigned i=0; i<nbuchar; i++)
//        {
//            in >> dataImage.m_data[i];
//        }
//
//        return in;
//    }
//
//    friend inline std::ostream& operator << (std::ostream& out, const BufferImageData & dataImage)
//    {
//        out <<  dataImage.m_width << " ";
//        out <<  dataImage.m_height<< " ";
//        out <<  dataImage.m_channel<< " ";
//        out <<  dataImage.m_depth<< " ";
//
//
//        for(unsigned i=0; i<dataImage.m_data.size(); i++)
//        {
//            out <<  dataImage.m_data[i];
//        }
//
//        return out;
//
//    }

private:
    std::vector<unsigned char> m_data;
    unsigned m_width;
    unsigned m_height;
    unsigned m_channel;
    unsigned m_depth;

};

}
