#pragma once

#include <assist/image/data/ImageTransform.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageTransformClass = core::RegisterObject("ImageTransform")
        .add<core::DataNode<ImageTransform> >();


}

