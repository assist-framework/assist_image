#pragma once

#include <ros2/image/ImageData.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image {

int DataIntClass = flow::RegisterObject("BufferImage")
        .add<flow::DataNode<BufferImageData> >();


}

