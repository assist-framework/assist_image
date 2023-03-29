#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::image {

int DataIntClass = core::RegisterObject("BufferImage")
        .add<core::DataNode<BufferImageData> >();

int BufferImageFactory = image::FactoryImage::RegisterClass()
		.add<BufferImageData>("BufferImageData");

}

