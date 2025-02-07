#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>


namespace assist::image {

class ImageInsight : public core::TaskNode  {
public:

    core::DataLinkIn<BaseImageData> d_imageIn;
    core::DataLinkOut<Vec3u> d_resolution;
    core::DataLinkOut<unsigned> d_channels;


    ImageInsight()
    : d_imageIn(initLink(&d_imageIn,"image", "Image loaded"))
    , d_resolution(initLink(&d_resolution, "resolution","Resolution"))
    , d_channels(initLink(&d_channels, "channels","Channels"))
    {
        installTask("execute", std::bind(&ImageInsight::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_imageIn,&d_resolution,&d_channels}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnModification::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    virtual void execute(core::TaskEvent *)
    {        
        d_resolution.setValue(Vec3u(d_imageIn.getValue().width(),d_imageIn.getValue().height(),d_imageIn.getValue().depth()));
        d_channels.setValue(d_imageIn.getValue().channels());
    }

};

}
