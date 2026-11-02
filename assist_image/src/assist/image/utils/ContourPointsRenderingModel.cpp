#include <assist/image/utils/ContourPointsRenderingModel.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {
int ContourPointsRenderingClass = core::ObjectFactory::RegisterObject()
    .add<ContourPointsRendering>("Displays patient-space tracked organ contour points.");
} // namespace assist::image::utils
