#include <assist/image/utils/ProjectionMatrixToCornersViewer.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {

int ProjectionMatrixToCornersViewerClass = assist::gl::OpenglFactory::RegisterGL()
.add<ProjectionMatrixToCornersViewer>();

}
