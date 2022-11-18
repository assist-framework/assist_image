#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/type/Vec.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/image/ImageData.h>


namespace ros2::image {

class ImageInsight : public flow::TaskNode  {
public:

    flow::DataLinkOut<unsigned> d_channels;
    flow::DataLinkOut<Vec3u> d_resolution;
    flow::DataLinkIn<BufferImageData> d_imageIn;


    ImageInsight()
    : d_imageIn(initLink(&d_imageIn,"image", "Image loaded"))
    , d_resolution(initLink(&d_resolution, "resolution","Resolution"))
    , d_channels(initLink(&d_channels, "channels","Channels"))
    {
        d_imageIn.addOption(flow::LinkOption::REQUIRED);
        d_resolution.addOption(flow::LinkOption::REQUIRED);
        d_channels.addOption(flow::LinkOption::REQUIRED);

    }

    virtual void execute() override
    {

        d_resolution->setValue(Vec3u(d_imageIn->getValue().width(),d_imageIn->getValue().height(),d_imageIn->getValue().depth()));
        d_channels->setValue(d_imageIn->getValue().channels());
    }

};

}
