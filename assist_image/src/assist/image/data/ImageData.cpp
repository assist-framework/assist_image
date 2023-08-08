#include <assist/image/data/ImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/utils/task/FreezeData.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::image {

int DataIntClass = core::RegisterObject("BufferImage")
.add_data<BufferImageData>();

int BufferImageFactory = image::FactoryImage::RegisterClass()
.add<BufferImageData>("BufferImageData");

int FreezeDataBufferImageDataFactory = core::RegisterObject("FreezeData<BufferImageData>")
.add_task<utils::FreezeData<BufferImageData>>();

}

