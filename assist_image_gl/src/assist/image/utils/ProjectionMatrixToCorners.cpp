#include <assist/image/utils/ProjectionMatrixToCorners.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::image::utils {

int ProjectionMatrixToCornersClass = core::ObjectFactory::RegisterObject()
.add<ProjectionMatrixToCorners>(R"(* The `ProjectionMatrixToCorners` component calculates the 3D positions of the four corners
     * of an image given a projection matrix, resolution, and depth. The optional `ProjectionMatrixToCornersViewer`
     * visualizes the camera frustum and the corner positions for debugging or visualization purposes.)"
);

int ProjectionMatrixToCornersViewerClass = assist::gl::VisualFactory::RegisterClass()
.add<ProjectionMatrixToCornersViewer>();

}
