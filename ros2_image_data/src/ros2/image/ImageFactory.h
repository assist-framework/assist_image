#pragma once


#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/DataNode.h>
#include <ros2/flow/model/TaskNode.h>

#include <ros2/flow/type/RigidTypes.h>
#include <ros2/image/ImageData.h>

namespace ros2::image {

class DataImage {
public:

    typedef std::shared_ptr<DataImage> SPtr;

    virtual void update(const BaseImageData* ) {};

    virtual std::string getType() const = 0;
};

template<class LIBRARY_T>
class CopyImageDataToT: public DataImage {
public:

	CopyImageDataToT(flow::TaskNode * owner, std::string type)
    : m_data(owner->flow::TaskNode::initLink(&m_data,"output","Data out"))
    , m_type(type) {
        m_data.setOption(flow::LinkOption::REQUIRED);
    }


    std::string getType() const override { return m_type; }

    void update(const BaseImageData* in) override
	{
		std::cout<<"TOTO"<<std::endl;
        if (!m_data.getOwner()->linksSatisfied()) return;
		std::cout<<"TOTO2"<<std::endl;

		m_data->beginEdit().copyFrom(in->width(),in->height(),in->channels(),in->depth(),in->data());
		m_data->endEdit();
	}

private:
    flow::DataLinkOut<LIBRARY_T> m_data;
    std::string m_type;
};

class FactoryImage {
public:

    class BaseCreator {
    public:
        typedef std::shared_ptr<BaseCreator> SPtr;

        virtual DataImage::SPtr createDataToT(std::string image_type,flow::TaskNode * owner) = 0;
    };

    template<class LIBRARY_T>
    class Creator : public BaseCreator {
    public:

        Creator(){}

		virtual DataImage::SPtr createDataToT(std::string ros_type,flow::TaskNode * owner) override {
            return DataImage::SPtr(new CopyImageDataToT<LIBRARY_T>(owner,ros_type));
        }
    };



    class RegisterClass {
    public:

        template<class LIBRARY_T>
        static RegisterClass    add(std::string typeName) {
            getFactory()->m_creators[typeName] = BaseCreator::SPtr(new Creator<LIBRARY_T>());
            getFactory()->m_keys.push_back(typeName);
            return RegisterClass();
        }

        operator int() { return 0; }
    };

    static DataImage::SPtr createDataToT(std::string ros_type,flow::TaskNode * container) {
        auto it = getFactory()->m_creators.find(ros_type);
        if (it == getFactory()->m_creators.end()) {
            std::cerr << "Cannot create suscription " << ros_type << " is not registered in the ros2 factory !!! " << std::endl;
            return NULL;
        }
        return it->second->createDataToT(ros_type,container);
    }

    static const std::vector<std::string> &  getRegisteredKeys() {
        return getFactory()->m_keys;
    }

private:
    static FactoryImage * getFactory();

    std::map<std::string, std::shared_ptr<BaseCreator> > m_creators;
    std::vector<std::string> m_keys;

	FactoryImage() {
        m_keys.push_back("");
    }
};

}
