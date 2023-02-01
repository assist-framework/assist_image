#pragma once

#include <ros2/image/ImageTransform.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image {

int ImageTransformClass = flow::RegisterObject("ImageTransform")
        .add<flow::DataNode<ImageTransform> >();


}

