#include <ros2/flow/ObjectFactory.h>
#include <ros2/image/ImageConvertor.h>

namespace ros2::image {

int ImageConvertorClass = flow::RegisterObject("ImageConvertor")
.add<ImageConvertor>();

}
