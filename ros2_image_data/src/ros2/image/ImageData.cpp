#pragma once

#include <ros2/image/ImageData.h>
#include <ros2/flow/ObjectFactory.h>
#include <ros2/image/ImageFactory.h>

namespace ros2::image {

int DataIntClass = flow::RegisterObject("BufferImage")
        .add<flow::DataNode<BufferImageData> >();

int BufferImageFactory = image::FactoryImage::RegisterClass()
		.add<BufferImageData>("BufferImageData");

}

