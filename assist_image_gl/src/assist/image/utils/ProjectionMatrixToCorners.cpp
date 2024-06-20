#include <assist/image/utils/ProjectionMatrixToCorners.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int ProjectionMatrixToCornersClass = core::RegisterObject("OpenCVProjectionToCorners")
.add_task<ProjectionMatrixToCorners>();

}
