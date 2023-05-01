#include <assist/core/ObjectFactory.h>
#include <assist/image/task/ImageConvertor.h>

namespace assist::image {

int ImageConvertorClass = core::RegisterObject("ImageConvertor")
.add_task<ImageConvertor>();

}
