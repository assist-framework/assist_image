#include <assist/core/ObjectFactory.h>
#include <assist/image/task/ImageFlip.h>

namespace assist::image {

int ImageFlipClass = core::RegisterObject("ImageFlip")
.add_task<ImageFlip>();

}
