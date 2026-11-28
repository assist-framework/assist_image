#include <assist/image/utils/ProjectionMatrixToCorners.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int ProjectionMatrixToCornersClass = core::ObjectFactory::RegisterObject()
.add<ProjectionMatrixToCorners>(R"(* Calculates the 3D corners of an image from a projection matrix, resolution, and depth. The optional frustum viewer is registered separately by assist_image_gl.)");

} // namespace assist::image::utils
