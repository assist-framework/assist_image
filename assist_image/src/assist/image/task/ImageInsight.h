#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/TaskNode.h>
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
        installTask({ &d_imageIn}, std::bind(&ImageInsight::execute,this))
        .addPolicy<core::TaskPolicy_Required>(std::list<core::BaseLink*>{&d_channels,&d_resolution})
        .addPolicy<core::TaskPolicy_OnConnectionAndModification>();

    }

    virtual void execute()
    {

        d_resolution.setValue(Vec3u(d_imageIn.getValue().width(),d_imageIn.getValue().height(),d_imageIn.getValue().depth()));
        d_channels.setValue(d_imageIn.getValue().channels());
    }

};

}
