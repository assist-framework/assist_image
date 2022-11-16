#include <ros2/image/VolumicImageSelector.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image {

int VolumicImageSelectorClass = flow::RegisterObject("VolumicImageSelector")
.add<VolumicImageSelector>();

}
