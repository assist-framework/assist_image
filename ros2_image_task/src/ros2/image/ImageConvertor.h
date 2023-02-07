#pragma once

#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/components/RTScheduler.h>
#include <ros2/image/ImageFactory.h>
#include <ros2/flow/type/DataListOption.h>

namespace ros2::image {

class ImageConvertor : public flow::TaskNode {
public:

	flow::Params<flow::ListOption<std::string> > d_type;
	flow::DataLinkIn<BaseImageData > d_input;

	ImageConvertor()
    : d_type(initParams(&d_type,flow::ListOption<std::string>(&FactoryImage::getRegisteredKeys()),"type","Type of the output image"))
	, d_input(initLink(&d_input,"input","Input image data"))
    , m_toImageT(NULL)
    {
		d_input.addOption(flow::LinkOption::REQUIRED);
        d_type.addCallback([=]() {
			m_toImageT = NULL;//first we delete
			m_toImageT = FactoryImage::createDataToT(d_type.getValue().toString(),this);
        });
    }


    virtual void execute() override
    {
		if(m_toImageT)
			m_toImageT->update(&(d_input->getValue()));
    }

private:
    DataImage::SPtr m_toImageT;

};

}
