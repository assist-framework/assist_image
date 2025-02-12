#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/image/data/ImageFactory.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::image {

class ImageConvertor : public core::TaskNode {
public:

//	core::Params<core::ListOption<std::string> > d_type;
    core::DataLinkIn<BufferImageData> d_input;
    core::DataLinkOut<BaseImageData > d_output;

	ImageConvertor()
//    : d_type(initParams(&d_type,core::ListOption<std::string>(&FactoryImage::getRegisteredKeys()),"type","Type of the output image"))
    : d_input(initLink(&d_input,"input","Input image data"))
    , d_output(initLink(&d_output,"output","output image data"))
    , m_toImageT(NULL)
    {

        installTask("execute", std::bind(&ImageConvertor::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_input,&d_output}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_input}))
        .addInputs(core::TaskInput_OnModification::create({&d_input}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        ;

//        d_type.addCallback([=]() {
//			m_toImageT = NULL;//first we delete
//			m_toImageT = FactoryImage::createDataToT(d_type.getValue().toString(),this);
//        });
    }


    virtual void execute(core::TaskEvent*)
    {
        m_toImageT = NULL;//first we delete
        m_toImageT = FactoryImage::createDataToT("BaseImageData",this);
		if(m_toImageT)
			m_toImageT->update(&(d_input.getValue()));
    }


private:
    DataImage::SPtr m_toImageT;
    core::LocalTask::SPtr m_task;

};

}
