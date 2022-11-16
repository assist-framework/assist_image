#pragma once

#include <memory>
#include <vector>
#include <cstring>
#include <ros2/flow/model/DataNode.h>
#include <ros2/flow/type/Quat.h>
#include <ros2/flow/type/Vec.h>

namespace ros2::image {

class BaseImageData  {
public:
    virtual unsigned width() const {return 0;};

    virtual unsigned height() const {return 0;};

    virtual unsigned channels() const {return 0;};

    virtual unsigned depth() const {return 0;};

    virtual const unsigned char * data() const
    {
        return NULL;
    };

    inline const unsigned char * data(unsigned i)
    {
        return data() + i*width()*height()*channels();
    }

    inline bool empty() {
        return width()*height()*channels() == 0;
    }

    friend inline std::istream& operator >> ( std::istream& in, BaseImageData & ) { return in; }

    friend inline std::ostream& operator << (std::ostream& out, const BaseImageData &) { return out; }
};

class BufferImageData : public BaseImageData {
public:
    unsigned width() const { return m_width; }
    unsigned height() const { return m_height; }
    unsigned channels() const { return m_channel; }
    unsigned depth() const { return m_depth; }
    const unsigned char * data() const { return m_data.data(); }


    BufferImageData() : m_width(0), m_height(0), m_channel(0), m_depth(0)
    {
        m_width = 500;
        m_height = 500;
        m_channel = 1;
        m_depth = 1;

        unsigned nbuchar = m_width*m_height*m_channel*m_depth;
        m_data.resize(nbuchar);
        for(unsigned i=0; i<nbuchar; i++)
        {
            m_data[i] = std::rand();
        }

    };
    BufferImageData(BufferImageData & in) : m_width(in.m_width), m_height(in.m_height), m_channel(in.m_channel), m_depth(in.m_depth)
    {
        if(in.empty()) return;
        unsigned nbuchar = m_width*m_height*m_channel*m_depth;
        m_data.resize(nbuchar);

        memcpy(m_data.data(), in.data(), nbuchar*sizeof(unsigned char));
    };

    friend inline std::istream& operator >> ( std::istream& in, BufferImageData & dataImage )
    {
        in >> dataImage.m_width;
        in >> dataImage.m_height;
        in >> dataImage.m_channel;
        in >> dataImage.m_depth;

        unsigned nbuchar = dataImage.m_width*dataImage.m_height*dataImage.m_channel*dataImage.m_depth;

        dataImage.m_data.resize(nbuchar);

        for(unsigned i=0; i<nbuchar; i++)
        {
            in >> dataImage.m_data[i];
        }

        return in;
    }

    friend inline std::ostream& operator << (std::ostream& out, const BufferImageData & dataImage)
    {
        out <<  dataImage.m_width << " ";
        out <<  dataImage.m_height<< " ";
        out <<  dataImage.m_channel<< " ";
        out <<  dataImage.m_depth<< " ";


        for(unsigned i=0; i<dataImage.m_data.size(); i++)
        {
            out << dataImage.m_data[i];
            if(i!=(dataImage.m_data.size()-1))
                out << " ";
        }

        return out;

    }

private:
    std::vector<unsigned char> m_data;
    unsigned m_width;
    unsigned m_height;
    unsigned m_channel;
    unsigned m_depth;

};

}
