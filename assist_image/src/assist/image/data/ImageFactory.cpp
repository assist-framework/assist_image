#include <assist/image/data/ImageFactory.h>
#include <assist/image/task/ImageConvertor.h>

namespace assist::image {

static FactoryImage * s_factory = NULL;

FactoryImage * FactoryImage::getFactory() {
    if (s_factory == NULL) s_factory = new FactoryImage();
    return s_factory;
}


template<class T>
CopyImageDataToT<T>::CopyImageDataToT(core::TaskNode *owner, std::string type)
: m_data(owner->core::TaskNode::initLink(&m_data,"output","Data out"))
, m_type(type)
, m_owner(owner)
{
	reinterpret_cast<ImageConvertor*>(m_owner)->getTask()->getRequirements()[0]->addLink(m_data);
	reinterpret_cast<ImageConvertor*>(m_owner)->getTask()->getInputs()[0]->addInput(m_data);
}


template<class T>
CopyImageDataToT<T>::~CopyImageDataToT()
{
	reinterpret_cast<ImageConvertor*>(m_owner)->getTask()->getRequirements()[0]->removeLink(m_data);
	reinterpret_cast<ImageConvertor*>(m_owner)->getTask()->getInputs()[0]->removeInput(m_data);
}

}
