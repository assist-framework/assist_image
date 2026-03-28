#pragma once


#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/model/nodes/TaskNode.h>

#include <assist/core/type/RigidTypes.h>
#include <assist/image/data/ImageData.h>

namespace assist::image {

class DataImage {
public:

    typedef std::shared_ptr<DataImage> SPtr;

    virtual void update(const BaseImageData* ) {}

    virtual std::string getType() const = 0;
};

template<class LIBRARY_T>
class CopyImageDataToT: public DataImage {
public:


	CopyImageDataToT(core::TaskNode *owner, std::string type)
    : m_data(core::make_initializer(owner,"output", "Output data link for the task"))
    , m_type(type)
    , m_owner(owner)
	{
        std::cerr << "assist/image/assist_image/assist_image/src/assist/image/data/ImageFactory::CopyImageDataToT is called but the code has been desactivated in the no_execmap branch" << std::endl;
//        (*(m_owner->getTasks().begin()))->getRequirements()[0]->addLink(&m_data);
//        (*(m_owner->getTasks().begin()))->getInputs()[0]->addInput(&m_data);
	}


	~CopyImageDataToT()
	{
        std::cerr << "assist/image/assist_image/assist_image/src/assist/image/data/ImageFactory::CopyImageDataToT is called but the code has been desactivated in the no_execmap branch" << std::endl;
//        (*(m_owner->getTasks().begin()))->getRequirements()[0]->removeLink(&m_data);
//        (*(m_owner->getTasks().begin()))->getInputs()[0]->removeInput(&m_data);
	}



	std::string getType() const override { return m_type; }

    void update(const BaseImageData* in) override
	{
        if (!m_data.isConnected()) return;
		if (in->empty()) return;
        m_data.beginEdit().copyFrom(in->width(),in->height(),in->channels(),in->depth(),in->volumeDepth(),in->data());
        m_data.endEdit();
	}

private:
    core::DataLinkOut<LIBRARY_T> m_data;
    std::string m_type;
	core::TaskNode * m_owner;
};

// class FactoryImage {
// public:

//     class BaseCreator {
//     public:
//         typedef std::shared_ptr<BaseCreator> SPtr;

//         virtual DataImage::SPtr createDataToT(std::string image_type,core::TaskNode * owner) = 0;
//     };

//     template<class LIBRARY_T>
//     class Creator : public BaseCreator {
//     public:

//         Creator(){}

// 		virtual DataImage::SPtr createDataToT(std::string ros_type,core::TaskNode * owner) override {
//             return DataImage::SPtr(new CopyImageDataToT<LIBRARY_T>(owner,ros_type));
//         }
//     };



//     class RegisterClass {
//     public:

//         template<class LIBRARY_T>
//         static RegisterClass    add(std::string typeName) {
//             getFactory()->m_creators[typeName] = BaseCreator::SPtr(new Creator<LIBRARY_T>());
//             getFactory()->m_keys.push_back(typeName);
//             return RegisterClass();
//         }

//         operator int() { return 0; }
//     };

//     static DataImage::SPtr createDataToT(std::string ros_type,core::TaskNode * container) {
//         auto it = getFactory()->m_creators.find(ros_type);
//         if (it == getFactory()->m_creators.end()) {
//             std::cerr << "Cannot create suscription " << ros_type << " is not registered in the assist factory !!! " << std::endl;
//             return NULL;
//         }
//         return it->second->createDataToT(ros_type,container);
//     }

//     static const std::vector<std::string> &  getRegisteredKeys() {
//         return getFactory()->m_keys;
//     }

// private:
//     static FactoryImage * getFactory();

//     std::map<std::string, std::shared_ptr<BaseCreator> > m_creators;
//     std::vector<std::string> m_keys;

// 	FactoryImage() {
//         m_keys.push_back("");
//     }
// };

}
