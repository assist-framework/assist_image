#include <assist/image/task/ChangeImageResolution.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ChangeImageResolutionClass = core::RegisterObject("ChangeImageResolution")
.add_task<ChangeImageResolution>();

}
