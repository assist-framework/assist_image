#pragma once

#include <memory>
#include <vector>
#include <cstring>
#include <ros2/image/ImageData.h>
#include <ros2/flow/type/Vec.h>
#include <ros2/flow/type/Quat.h>

namespace ros2::image {


class VolumeInternalImageData : public InternalImageData {
public:
    class VolumeImageTransform {
    public:
        void setPos(const Vector3 & p) { m_position = p; }

        void setScale(const Vector3 & s) { m_scale = s; }

        void setOrientation(const Quat & q) { m_orientation = q; }

    private:
        Vector3 m_position;
        Vector3 m_scale;
        Quat m_orientation;
    };

    typedef std::shared_ptr<VolumeInternalImageData> SPtr;

    virtual unsigned depth() const = 0;

    virtual const VolumeImageTransform * transform() const = 0;

    virtual VolumeImageTransform * transform() = 0;

};

class EmptyVolumeInternalImageData : public VolumeInternalImageData {
public:
    unsigned width() const { return 0; }
    unsigned height() const { return 0; }
    unsigned channels() const { return 0; }
    unsigned depth() const { return 0; }

    const unsigned char * data() const { return NULL; }

    const VolumeImageTransform * transform() const { return NULL; }

    VolumeImageTransform * transform() { return NULL; }

    static VolumeInternalImageData::SPtr get() {
        static VolumeInternalImageData::SPtr s_empty(new EmptyVolumeInternalImageData());
        return s_empty;
    }

};


//This class will neve be instantiated
//It must be defined in each plugin according to the desired type of image
template<class T>
class TVolumeInternalImageData : public VolumeInternalImageData {
public:

    typedef std::shared_ptr<TVolumeInternalImageData<T>> SPtr;

    TVolumeInternalImageData(TVolumeInternalImageData::SPtr d);

    unsigned width() const override;

    unsigned height() const override;

    unsigned channels() const override;

    unsigned depth() const;

    const unsigned char * data() const override;

    const T & cget() const;

    const T & get();


};


class VolumeImageData {
public:

    VolumeImageData()
    : m_data(EmptyVolumeInternalImageData::get()) {}

    unsigned width() const { return m_data->width(); }

    unsigned height() const { return m_data->height(); }

    unsigned depth() const { return m_data->depth(); }

    const unsigned char * data() const { return m_data->data(); }

    unsigned channels() const { return m_data->channels(); }

    inline bool empty() const {
        return width()*height()*channels()*depth() == 0;
    }

//    template<class T>
//    inline void operator=(const T & d) { _from(d); }

//    template<class T>
//    inline operator T&() const { return get<T>(); }

    template<class T>
    const T & cget() const {
        if (typename TInternalImageData<T>::SPtr p = std::dynamic_pointer_cast<TInternalImageData<T> >(m_data))
            return p->cget();

        //automatic copy from previous type
        TInternalImageData<T> * ptr = new TInternalImageData<T>(m_data);
        m_data=InternalImageData::SPtr(ptr);
        return ptr->cget();
    }

    template<class T>
    T & get() {
        if (typename TInternalImageData<T>::SPtr p = std::dynamic_pointer_cast<TInternalImageData<T> >(m_data))
            return p->get();

        //automatic copy from previous type
        TInternalImageData<T> * ptr = new TInternalImageData<T>(m_data);
        m_data=InternalImageData::SPtr(ptr);
        return ptr->get();
    }

    const VolumeInternalImageData::VolumeImageTransform * transform() const { return m_data->transform(); }

    VolumeInternalImageData::VolumeImageTransform * transform() { return m_data->transform(); }

private:
    mutable VolumeInternalImageData::SPtr m_data;
};


inline std::istream& operator >> ( std::istream& in, VolumeImageData & ) { return in; }

inline std::ostream& operator << (std::ostream& out, const VolumeImageData &) { return out; }


}
