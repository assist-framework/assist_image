#include <assist/image/task/VolumicImageSelector.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumicImageSelectorClass = core::RegisterObject("VolumicImageSelector")
.add_task<VolumicImageSelector>();

}
