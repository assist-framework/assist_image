#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <type_traits>
#include <vector>

#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/Vec.h>

namespace assist::image {

/**
 * Scalar storage type carried by an image channel.
 *
 * Existing image producers do not have to set it explicitly: BaseImageData
 * preserves the historical ASSIST convention (8-bit data, mono uint16 and
 * mono float32 inferred from depth()).  New producers should expose the exact
 * type so renderers no longer have to guess it from the byte depth.
 */
enum class PixelType : std::uint8_t {
    Unknown = 0,
    UInt8,
    UInt16,
    Int16,
    UInt32,
    Int32,
    Float32,
    Float64
};

inline PixelType inferLegacyPixelType(unsigned channels, unsigned depth)
{
    if (depth == sizeof(std::uint8_t))
        return PixelType::UInt8;
    if (channels == 1 && depth == sizeof(std::uint16_t))
        return PixelType::UInt16;
    if (channels == 1 && depth == sizeof(float))
        return PixelType::Float32;
    return PixelType::Unknown;
}

template<class T>
constexpr PixelType pixelTypeOf()
{
    using Value = std::remove_cv_t<T>;
    if constexpr (std::is_same_v<Value, std::uint8_t> ||
                  std::is_same_v<Value, unsigned char>)
        return PixelType::UInt8;
    else if constexpr (std::is_same_v<Value, std::uint16_t>)
        return PixelType::UInt16;
    else if constexpr (std::is_same_v<Value, std::int16_t>)
        return PixelType::Int16;
    else if constexpr (std::is_same_v<Value, std::uint32_t>)
        return PixelType::UInt32;
    else if constexpr (std::is_same_v<Value, std::int32_t>)
        return PixelType::Int32;
    else if constexpr (std::is_same_v<Value, float>)
        return PixelType::Float32;
    else if constexpr (std::is_same_v<Value, double>)
        return PixelType::Float64;
    else
        return PixelType::Unknown;
}

class BaseImageData {
public:
    virtual ~BaseImageData() = default;

    virtual unsigned width() const = 0;
    virtual unsigned height() const = 0;
    virtual unsigned channels() const = 0;
    virtual unsigned depth() const = 0;        // storage bytes per channel (not the Z dimension)
    virtual unsigned volumeDepth() const = 0; // number of slices along image Z

    unsigned bytesPerChannel() const { return depth(); }
    unsigned slices() const { return volumeDepth(); }

    virtual unsigned char * data() = 0;
    virtual const unsigned char * data() const = 0;

    /** Exact scalar type when known. Old image classes remain compatible. */
    virtual PixelType pixelType() const {
        return inferLegacyPixelType(channels(), depth());
    }

    /** Bytes between the starts of two consecutive rows. */
    virtual std::size_t rowStrideBytes() const {
        return static_cast<std::size_t>(width()) * channels() * depth();
    }

    /** Bytes between the starts of two consecutive volume slices. */
    virtual std::size_t sliceStrideBytes() const {
        return rowStrideBytes() * height();
    }

    /** True when data() is owned by the image object itself. */
    virtual bool ownsData() const { return true; }

    std::size_t packedRowBytes() const {
        return static_cast<std::size_t>(width()) * channels() * depth();
    }

    std::size_t buffersize() const {
        return packedRowBytes() * height() * volumeDepth();
    }

    bool isPacked() const {
        return rowStrideBytes() == packedRowBytes() &&
               sliceStrideBytes() == rowStrideBytes() * height();
    }

    bool empty() const { return buffersize() == 0 || data() == nullptr; }
};

/**
 * ASSIST image buffer.
 *
 * Historical behaviour is preserved: constructors, resize(), copyFrom(), copy
 * construction/assignment and mutable dataVector() all produce an owned,
 * packed buffer.  New zero-copy producers can publish a read-mostly external
 * view with setExternalView().  A request for mutable storage materialises that
 * view into an owned packed buffer automatically.
 */
class BufferImageData : public BaseImageData {
public:
    BufferImageData()
        : m_width(0), m_height(0), m_channels(3), m_depth(1), m_volumeDepth(1),
          m_pixelType(PixelType::UInt8)
    {}

    BufferImageData(unsigned width, unsigned height, unsigned channels,
                    unsigned depth, unsigned volumeDepth = 1)
        : BufferImageData()
    {
        resize(width, height, channels, depth, volumeDepth);
    }

    BufferImageData(unsigned width, unsigned height, unsigned channels,
                    unsigned depth, unsigned volumeDepth,
                    const unsigned char * data)
        : BufferImageData()
    {
        copyFrom(width, height, channels, depth, volumeDepth, data);
    }

    BufferImageData(const BufferImageData& in)
        : BufferImageData()
    {
        deepCopyFrom(in);
    }

    BufferImageData(BufferImageData&&) noexcept = default;

    inline void copyFrom(unsigned width, unsigned height, unsigned channels,
                         unsigned depth, unsigned volumeDepth,
                         const unsigned char * data)
    {
        resize(width, height, channels, depth, volumeDepth);
        if (!m_data.empty() && data != nullptr)
            std::memcpy(m_data.data(), data, m_data.size());
    }

    /** Deep-copy any BaseImageData, including strided/external image views. */
    inline void copyFrom(const BaseImageData& in)
    {
        if (static_cast<const BaseImageData*>(this) != &in)
            deepCopyFrom(in);
    }

    inline void resize(unsigned w, unsigned h, unsigned c = 3,
                       unsigned d = 1, unsigned volumeDepth = 1)
    {
        m_width = w;
        m_height = h;
        m_channels = c;
        m_depth = d;
        m_volumeDepth = volumeDepth;
        m_pixelType = inferLegacyPixelType(c, d);
        m_rowStride = packedRowBytesFor(w, c, d);
        m_sliceStride = m_rowStride * h;
        m_externalData = nullptr;
        m_external = false;
        m_externalCache.clear();
        m_data.resize(buffersize());
    }

    /**
     * Allocate an owned packed image while explicitly describing its scalar
     * type. This is intended for file formats such as DICOM where signed and
     * unsigned samples can use the same byte depth and therefore cannot be
     * distinguished by the legacy depth-based inference.
     */
    inline void resizeTyped(unsigned w, unsigned h, unsigned c,
                            PixelType type, unsigned bytesPerChannel,
                            unsigned volumeDepth = 1)
    {
        resize(w, h, c, bytesPerChannel, volumeDepth);
        m_pixelType = type;
    }

    template<class T>
    inline void resizeTyped(unsigned w, unsigned h, unsigned c = 1,
                            unsigned volumeDepth = 1)
    {
        resizeTyped(w, h, c, pixelTypeOf<T>(), sizeof(T), volumeDepth);
    }

    /**
     * Publish externally owned image memory without copying it.
     *
     * The producer is responsible for keeping ptr valid until it replaces or
     * clears the view.  rowStrideBytes/sliceStrideBytes default to packed
     * storage.  Texture consumers can therefore handle cv::Mat-style padded
     * rows as well as tightly packed gVXR images.
     */
    template<class T>
    void setExternalView(const T* ptr,
                         unsigned w,
                         unsigned h,
                         unsigned c = 1,
                         std::size_t rowStrideBytes = 0,
                         unsigned volumeDepth = 1,
                         std::size_t sliceStrideBytes = 0)
    {
        setExternalViewRaw(
            static_cast<const void*>(ptr), pixelTypeOf<T>(), sizeof(T),
            w, h, c, rowStrideBytes, volumeDepth, sliceStrideBytes);
    }

    void setExternalViewRaw(const void* ptr,
                            PixelType type,
                            unsigned bytesPerChannel,
                            unsigned w,
                            unsigned h,
                            unsigned c = 1,
                            std::size_t rowStrideBytes = 0,
                            unsigned volumeDepth = 1,
                            std::size_t sliceStrideBytes = 0)
    {
        m_width = w;
        m_height = h;
        m_channels = c;
        m_depth = bytesPerChannel;
        m_volumeDepth = volumeDepth;
        m_pixelType = type == PixelType::Unknown
            ? inferLegacyPixelType(c, bytesPerChannel)
            : type;

        const std::size_t packedRow = packedRowBytesFor(w, c, bytesPerChannel);
        m_rowStride = rowStrideBytes ? rowStrideBytes : packedRow;
        m_sliceStride = sliceStrideBytes ? sliceStrideBytes : m_rowStride * h;
        m_externalData = reinterpret_cast<const unsigned char*>(ptr);
        m_external = true;
        m_data.clear();
        m_externalCache.clear();
    }

    /** Invalidate an external view without dereferencing it. */
    void clearExternalView()
    {
        if (!m_external)
            return;
        m_externalData = nullptr;
        m_external = false;
        m_width = 0;
        m_height = 0;
        m_channels = 3;
        m_depth = 1;
        m_volumeDepth = 1;
        m_pixelType = PixelType::UInt8;
        m_rowStride = 0;
        m_sliceStride = 0;
        m_externalCache.clear();
        m_data.clear();
    }

    const unsigned char * data() const override {
        return m_external ? m_externalData : (m_data.empty() ? nullptr : m_data.data());
    }

    unsigned char * data() override {
        if (m_external)
            materializeOwned();
        return m_data.empty() ? nullptr : m_data.data();
    }

    const unsigned char * operator[](unsigned i) const {
        const auto* base = data();
        if (!base || i >= m_volumeDepth)
            return nullptr;
        return base + static_cast<std::size_t>(i) * sliceStrideBytes();
    }

    unsigned width() const override { return m_width; }
    unsigned height() const override { return m_height; }
    unsigned channels() const override { return m_channels; }
    unsigned depth() const override { return m_depth; }
    unsigned volumeDepth() const override { return m_volumeDepth; }
    PixelType pixelType() const override { return m_pixelType; }
    std::size_t rowStrideBytes() const override {
        return m_rowStride ? m_rowStride : packedRowBytes();
    }
    std::size_t sliceStrideBytes() const override {
        return m_sliceStride ? m_sliceStride : rowStrideBytes() * m_height;
    }
    bool ownsData() const override { return !m_external; }
    bool isExternalView() const { return m_external; }

    /**
     * Historical vector access remains available. A mutable vector necessarily
     * implies ownership, so an external view is materialised before returning.
     */
    inline std::vector<unsigned char>& dataVector() {
        if (m_external)
            materializeOwned();
        return m_data;
    }

    /**
     * Const vector access is a compatibility fallback for old algorithms. It
     * returns a packed snapshot while leaving the image itself as an external
     * zero-copy view.
     */
    inline const std::vector<unsigned char>& dataVector() const {
        if (!m_external)
            return m_data;
        packExternalInto(m_externalCache);
        return m_externalCache;
    }

    inline BufferImageData& operator=(const BufferImageData& in)
    {
        if (this != &in)
            deepCopyFrom(in);
        return *this;
    }

    BufferImageData& operator=(BufferImageData&&) noexcept = default;

    inline BufferImageData& operator=(const BaseImageData& in)
    {
        if (static_cast<const BaseImageData*>(this) != &in)
            deepCopyFrom(in);
        return *this;
    }

private:
    static std::size_t packedRowBytesFor(unsigned w, unsigned c, unsigned d)
    {
        return static_cast<std::size_t>(w) * c * d;
    }

    void deepCopyFrom(const BaseImageData& in)
    {
        m_width = in.width();
        m_height = in.height();
        m_channels = in.channels();
        m_depth = in.depth();
        m_volumeDepth = in.volumeDepth();
        m_pixelType = in.pixelType();
        m_rowStride = packedRowBytesFor(m_width, m_channels, m_depth);
        m_sliceStride = m_rowStride * m_height;
        m_external = false;
        m_externalData = nullptr;
        m_externalCache.clear();
        m_data.resize(buffersize());

        const unsigned char* source = in.data();
        if (!source || m_data.empty())
            return;

        const std::size_t rowBytes = m_rowStride;
        for (unsigned z = 0; z < m_volumeDepth; ++z) {
            const unsigned char* sourceSlice =
                source + static_cast<std::size_t>(z) * in.sliceStrideBytes();
            unsigned char* destinationSlice =
                m_data.data() + static_cast<std::size_t>(z) * m_sliceStride;
            for (unsigned y = 0; y < m_height; ++y) {
                std::memcpy(
                    destinationSlice + static_cast<std::size_t>(y) * m_rowStride,
                    sourceSlice + static_cast<std::size_t>(y) * in.rowStrideBytes(),
                    rowBytes);
            }
        }
    }

    void packExternalInto(std::vector<unsigned char>& destination) const
    {
        destination.resize(buffersize());
        if (!m_externalData || destination.empty())
            return;

        const std::size_t packedRow = packedRowBytes();
        const std::size_t packedSlice = packedRow * m_height;
        for (unsigned z = 0; z < m_volumeDepth; ++z) {
            const unsigned char* sourceSlice =
                m_externalData + static_cast<std::size_t>(z) * sliceStrideBytes();
            unsigned char* destinationSlice =
                destination.data() + static_cast<std::size_t>(z) * packedSlice;
            for (unsigned y = 0; y < m_height; ++y) {
                std::memcpy(
                    destinationSlice + static_cast<std::size_t>(y) * packedRow,
                    sourceSlice + static_cast<std::size_t>(y) * rowStrideBytes(),
                    packedRow);
            }
        }
    }

    void materializeOwned()
    {
        if (!m_external)
            return;

        std::vector<unsigned char> packed;
        packExternalInto(packed);
        m_data.swap(packed);
        m_externalData = nullptr;
        m_external = false;
        m_rowStride = packedRowBytes();
        m_sliceStride = m_rowStride * m_height;
        m_externalCache.clear();
    }

private:
    std::vector<unsigned char> m_data;
    mutable std::vector<unsigned char> m_externalCache;
    const unsigned char* m_externalData = nullptr;
    unsigned m_width = 0;
    unsigned m_height = 0;
    unsigned m_channels = 3;
    unsigned m_depth = 1;
    unsigned m_volumeDepth = 1;
    PixelType m_pixelType = PixelType::UInt8;
    std::size_t m_rowStride = 0;
    std::size_t m_sliceStride = 0;
    bool m_external = false;
};

} // namespace assist::image
