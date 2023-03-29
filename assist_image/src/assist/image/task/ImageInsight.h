#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/TaskNode.h>
#include <assist/image/data/ImageData.h>


namespace assist::image {

class ImageInsight : public core::TaskNode  {
public:

    core::DataLinkOut<unsigned> d_channels;
    core::DataLinkOut<Vec3u> d_resolution;
    core::DataLinkIn<BaseImageData> d_imageIn;


    ImageInsight()
    : d_imageIn(initLink(&d_imageIn,"image", "Image loaded"))
    , d_resolution(initLink(&d_resolution, "resolution","Resolution"))
    , d_channels(initLink(&d_channels, "channels","Channels"))
    {
        d_imageIn.addOption(core::LinkOption::REQUIRED);
        d_resolution.addOption(core::LinkOption::REQUIRED);
        d_channels.addOption(core::LinkOption::REQUIRED);

    }

    virtual void execute() override
    {

        d_resolution->setValue(Vec3u(d_imageIn->getValue().width(),d_imageIn->getValue().height(),d_imageIn->getValue().depth()));
        d_channels->setValue(d_imageIn->getValue().channels());
    }

};

}
