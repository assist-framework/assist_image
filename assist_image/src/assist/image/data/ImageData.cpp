#include <assist/image/data/ImageData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageFactory.h>

namespace assist::image {

int DataIntClass = core::ObjectFactory::RegisterData()
.add<BufferImageData>(R"(* The `BufferImageData` class represents an image buffer storing pixel data
   * in memory, supporting 2D and volumetric images. It manages width, height,
   * number of channels, pixel depth, and volume depth, and provides methods to
   * resize, copy, and access raw image data. The class enables direct manipulation
   * of image bytes while preserving image dimensions and structure, supporting
   * downstream image processing tasks.)");

int BufferImageFactory = image::FactoryImage::RegisterClass()
.add<BufferImageData>("BufferImageData");

}

