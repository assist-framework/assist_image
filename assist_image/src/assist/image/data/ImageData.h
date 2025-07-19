#pragma once

#include <vector>
#include <cstring>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/Vec.h>

namespace assist::image {

class BaseImageData {
public:
    virtual unsigned width() const = 0;
    virtual unsigned height() const = 0;
    virtual unsigned channels() const = 0;
    virtual unsigned depth() const = 0;        // bytes per channel
    virtual unsigned volumeDepth() const = 0; // number of slices

    virtual unsigned char * data() = 0;
    virtual const unsigned char * data() const = 0;

    unsigned buffersize() const {
        return width() * height() * channels() * depth() * volumeDepth();
    }

    bool empty() const { return buffersize() == 0; }

    friend inline std::istream& operator >> ( std::istream& in, BaseImageData & ) { return in; }

    friend inline std::ostream& operator << (std::ostream& out, const BaseImageData &) { return out; }

};

class BufferImageData : public BaseImageData  {
public:
    BufferImageData()
        : m_width(0), m_height(0), m_channels(3), m_depth(1), m_volumeDepth(1)
    {}

    BufferImageData(unsigned width, unsigned height, unsigned channels, unsigned depth, unsigned volumeDepth = 1)
        : m_width(width), m_height(height), m_channels(channels), m_depth(depth), m_volumeDepth(volumeDepth)
    {
        resize(width, height, channels, depth, volumeDepth);
    }

    BufferImageData(unsigned width, unsigned height, unsigned channels, unsigned depth, unsigned volumeDepth, const unsigned char * data)
        : m_width(width), m_height(height), m_channels(channels), m_depth(depth), m_volumeDepth(volumeDepth)
    {
        copyFrom(width, height, channels, depth, volumeDepth, data);
    }

    BufferImageData(const BufferImageData & in) {
        copyFrom(in.m_width, in.m_height, in.m_channels, in.m_depth, in.m_volumeDepth, in.m_data.data());
    }

    inline void copyFrom(unsigned width, unsigned height, unsigned channels, unsigned depth, unsigned volumeDepth, const unsigned char * data) {
        resize(width, height, channels, depth, volumeDepth);
        if (!m_data.empty() && data != nullptr)
            memcpy(m_data.data(), data, m_data.size() * sizeof(unsigned char));
    }

    inline void resize(unsigned w, unsigned h, unsigned c = 3, unsigned d = 1, unsigned volumeDepth = 1) {
        m_width = w;
        m_height = h;
        m_channels = c;
        m_depth = d;
        m_volumeDepth = volumeDepth;

        unsigned totalBytes = m_width * m_height * m_channels * m_depth * m_volumeDepth;
        m_data.resize(totalBytes);
    }

    const unsigned char * data() const override {
        return m_data.data();
    }

    unsigned char * data() override {
        return m_data.data();
    }

    // Access raw data pointer to a specific volume slice (for volumetric images)
    const unsigned char * operator[](unsigned i) const {
        unsigned sliceSize = m_width * m_height * m_channels * m_depth;
        return data() + i * sliceSize;
    }

    unsigned width() const override { return m_width; }

    unsigned height() const override { return m_height; }

    unsigned channels() const override { return m_channels; }

    unsigned depth() const override { return m_depth; }

    unsigned volumeDepth() const override { return m_volumeDepth; }

    inline std::vector<unsigned char> & dataVector() { return m_data; }

    inline const std::vector<unsigned char> & dataVector() const { return m_data; }

    inline BufferImageData& operator = (const BufferImageData& in)
    {
        m_width = in.m_width;
        m_height = in.m_height;
        m_channels = in.m_channels;
        m_depth = in.m_depth;
        m_volumeDepth = in.m_volumeDepth;
        m_data = in.m_data;
        return *this;
    }

    inline BufferImageData& operator = (const BaseImageData& in)
    {
        copyFrom(in.width(), in.height(), in.channels(), in.depth(), in.volumeDepth(), in.data());
        return *this;
    }

protected:
    std::vector<unsigned char> m_data;
    unsigned m_width;
    unsigned m_height;
    unsigned m_channels;
    unsigned m_depth;
    unsigned m_volumeDepth;
};

} // namespace assist::image
