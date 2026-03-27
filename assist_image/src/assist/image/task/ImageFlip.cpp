#include <assist/core/ObjectFactory.h>
#include <assist/image/task/ImageFlip.h>

namespace assist::image {

int ImageFlipClass = core::ObjectFactory::RegisterObject()
.add<ImageFlip>(R"(* The `ImageFlip` task vertically flips an input image each time a signal is
   * received. It mirrors the image along the horizontal axis by reversing the
   * order of scanlines and outputs the resulting flipped `BufferImageData`.)"
);

}
