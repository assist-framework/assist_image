#pragma once

#include <memory>
#include <vector>
#include <cstring>
#include <ros2/flow/data/Data.h>
#include <ros2/flow/BaseObject.h>
#include <ros2/flow/type/Quat.h>
#include <ros2/flow/type/Vec.h>

namespace ros2::image {

class InternalImageData {
public:
    typedef std::shared_ptr<InternalImageData> SPtr;

    virtual unsigned width() const = 0;

    virtual unsigned height() const = 0;

    virtual unsigned channels() const = 0;

    virtual unsigned depth() const = 0;

    virtual const unsigned char * data() const = 0;

    inline const unsigned char * data(unsigned i)
    {
        return data() + i*width()*height()*channels();
    }

    inline bool empty() {
        return width()*height()*channels() == 0;
    }

    virtual SPtr copy() const = 0;

};

class EmptyInternalImageData : public InternalImageData {
public:
    unsigned width() const { return 0; }
    unsigned height() const { return 0; }
    unsigned channels() const { return 0; }
    unsigned depth() const { return 0; }
    const unsigned char * data() const { return NULL; }
    SPtr copy() const { return NULL; }

    static InternalImageData::SPtr get() {
        static InternalImageData::SPtr s_empty(new EmptyInternalImageData());
        return s_empty;
    }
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

    unsigned channels() const override;

    unsigned depth() const override;

    const unsigned char * data() const override;

    const T & cget() const;

    const T & get();

    virtual InternalImageData::SPtr copy() const override;
};

class VolumeImageTransform {
public:
    void setPos(const Vector3 & p) { m_position = p; }

    void setScale(const Vector3 & s) { m_scale = s; }

    void setOrientation(const Quat & q) { m_orientation = q; }

    Vector3 getPos() const { return m_position; }

    Vector3 getScale() const { return m_scale; }

    Quat getOrientation() const { return m_orientation; }

private:
    Vector3 m_position;
    Vector3 m_scale;
    Quat m_orientation;


};

inline std::istream& operator >> ( std::istream& in, VolumeImageTransform & data)
{
    Vec3d pose;
    Vec3d scale;
    Quat orientation;

    in >> pose >> scale >> orientation;

    data.setOrientation(orientation);
    data.setPos(pose);
    data.setScale(scale);

    return in;
}

inline std::ostream& operator << (std::ostream& out, const VolumeImageTransform & data)
{
    return  out << data.getPos() << data.getScale() << data.getOrientation();
}

inline std::istream& operator >> ( std::istream& in, InternalImageData::SPtr & ) { return in; }

inline std::ostream& operator << (std::ostream& out, const InternalImageData::SPtr &) { return out; }

class DataImage : public flow::BaseData {
public:

//    DataImage(const typename Data<InternalImageData::SPtr>::InitData & init)
//    : flow::BaseData(init.m_name,init.m_help,init.m_object)
//    , m_local(false) {
//        this->m_value = image::EmptyInternalImageData::get();
//    }

    DataImage(const std::string & name, const std::string & help, flow::BaseObject * o)
    : flow::BaseData(name,help,o)
    , m_link(NULL)
    , m_local(false) {
        this->m_value = image::EmptyInternalImageData::get();
    }

    template<class T>
    const T & getValue() const {
        InternalImageData::SPtr currentValue = getBaseValue();

        if (typename TInternalImageData<T>::SPtr p = std::dynamic_pointer_cast<TInternalImageData<T> >(currentValue))
            return p->cget();

        std::cout << this->getOwner()->getName() << " starts conversion" << std::endl;

        //automatic copy from previous type
        TInternalImageData<T> * image = new TInternalImageData<T>(currentValue);
        m_value = InternalImageData::SPtr(image);
        m_local = true;
        return image->get();
    }

    template<class T>
    T & beginEdit() {
        if (m_link) {
            TInternalImageData<T> * image = new TInternalImageData<T>(m_link->getBaseValue());
            m_value = InternalImageData::SPtr(image);
            delInput(m_link);
            m_link = NULL;// unlink wait for another notification to relink
            m_local = false;
            return image->get();
        }

        InternalImageData::SPtr currentValue = getBaseValue();

        if (typename TInternalImageData<T>::SPtr p = std::dynamic_pointer_cast<TInternalImageData<T> >(currentValue))
            return p->get();

        std::cout << "BEGIN EDIT CONVERSION NO LINK" << std::endl;

        //automatic copy from previous type
        TInternalImageData<T> * image = new TInternalImageData<T>(currentValue);
        m_value = InternalImageData::SPtr(image);
        return image->get();
    }

    std::string getValueTypeString() const {
        return flow::helper::NameDecoder::decodeFullName(typeid(DataImage));
    }

    void setValue( const char *) override {}

    void endEdit() override {
        notifyEndEdit();
    }

    std::string getValueString() const { return ""; }

    std::string getLinkPath() const {
        if (m_link == NULL) return "";
        return std::string("@") + m_link->getPath();
    }

    bool isLinked() const override {
        return m_link!=NULL;
    }

    bool acceptInput(DDGNode * in) override {
        if (! (m_option&flow::DataOption::IN)) return false;
        if (m_link != NULL) return false;
        if (DataImage* d  = dynamic_cast<DataImage*>(in)) {
            if (! (d->m_option&flow::DataOption::OUT)) return false;
            return true;
        }
        return false;
    }

    bool acceptOutput(DDGNode * /*out*/) override {
        //if (m_output.find(out) != m_output.cend()) return false;
        //return out->acceptInput(this);
        return true;
    }


    void notify_addInput(DDGNode * in) override {
        if (DataImage* data = dynamic_cast<DataImage*>(in)) {
            m_link = data;
            m_local = false;
            notify_connect(m_link);
            notifyEndEdit();
        }
    }

    void notify_addOutput(DDGNode * in) override {
        if (BaseData* din = dynamic_cast<BaseData*>(in))
            din->notify_connect(this);
    }

    void notify_delOutput(DDGNode * in) override {
        if (BaseData* din = dynamic_cast<BaseData*>(in)) {
            din->notify_disconnect(this);
        }
    }

    void notify_delInput(DDGNode * in) override {
        if (m_link == in) {
            m_value = m_link->getBaseValue()->copy();
            notify_disconnect(m_link);
            m_link = NULL;
        }
    }

    void notifyEndEdit() override {
        m_local = false;
        BaseData::notifyEndEdit();
    }

    InternalImageData::SPtr getBaseValue() const {
        if (m_link) {
            if (m_local) {
                std::cout << this->getOwner()->getName() << " gives local image" << std::endl;
                return m_value;
            } else return m_link->getBaseValue();
        }
        return m_value;
    }

private:
    mutable InternalImageData::SPtr m_value;
    mutable DataImage * m_link;
    mutable bool m_local;

};

}
