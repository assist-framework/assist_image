#include <assist/image/utils/ProjectionMatrixToCorners.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::image::utils {

int ProjectionMatrixToCornersClass = core::RegisterObject("OpenCVProjectionToCorners")
.add_task<ProjectionMatrixToCorners>();

int ProjectionMatrixToCornersViewerClass = assist::gl::VisualFactory::RegisterClass()
.add_gl<ProjectionMatrixToCorners ,ProjectionMatrixToCornersViewer >();

}
