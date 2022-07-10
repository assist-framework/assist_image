#pragma once

#include <memory>
#include <vector>
#include <cstring>

namespace ros2::image {

class InternalImageData {
public:
    typedef std::shared_ptr<InternalImageData> SPtr;

    virtual unsigned width() const = 0;

    virtual unsigned height() const = 0;

    virtual unsigned spectrum() const = 0;

    virtual const unsigned char * data() const = 0;

};

//This class will neve be instantiated
//It must be defined in each plugin according to the desired type of image
template<class T>
class TInternalImageData : public InternalImageData {
public:

    typedef std::shared_ptr<TInternalImageData<T>> SPtr;

    TInternalImageData(InternalImageData::SPtr d);

    unsigned width() const override;

    unsigned height() const override;

    unsigned spectrum() const override;

    const unsigned char * data() const override;

    const T & cget() const;

    const T & get();
};

class EmptyInternalImageData : public InternalImageData {
public:
    unsigned width() const { return 0; }
    unsigned height() const { return 0; }
    unsigned spectrum() const { return 0; }
    const unsigned char * data() const { return NULL; }

    static InternalImageData::SPtr get() {
        static InternalImageData::SPtr s_empty(new EmptyInternalImageData());
        return s_empty;
    }
};

class ImageData {
public:

    ImageData()
    : m_data(EmptyInternalImageData::get()) {}

    unsigned width() const { return m_data->width(); }

    unsigned height() const { return m_data->height(); }

    const unsigned char * data() const { return m_data->data(); }

    unsigned spectrum() const { return m_data->spectrum(); }

    inline bool empty() const {
        return width()*height()*spectrum() == 0;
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

//    template<class T>
//    inline void from(const T & img) {
//        if (typename TInternalImageData<T>::SPtr p = std::dynamic_pointer_cast<TInternalImageData<T> >(m_data))
//            p->set(img);

//        //automatic conversion to another type
//        m_data=InternalImageData::SPtr(new TInternalImageData<T>(img));
//    }

private:
    mutable InternalImageData::SPtr m_data;



};

inline std::istream& operator >> ( std::istream& in, ImageData & ) { return in; }

inline std::ostream& operator << (std::ostream& out, const ImageData &) { return out; }


}
