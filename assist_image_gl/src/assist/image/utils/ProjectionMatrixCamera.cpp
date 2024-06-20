#include <assist/image/utils/ProjectionMatrixCamera.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int ProjectionMatrixCameraClass = core::RegisterObject("ProjectionMatrixCamera")
.add_task<ProjectionMatrixCamera>();

}

