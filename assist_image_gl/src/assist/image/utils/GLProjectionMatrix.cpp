#include <assist/image/utils/GLProjectionMatrix.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::image::utils {

int GLProjectionMatrixClass = core::RegisterObject()
.add_task<GLProjectionMatrix>(R"(* The `GLProjectionMatrix` component captures the current OpenGL viewport
     * resolution and model-view matrix, storing them as output data. It also
     * provides a `VisualModel` subclass for visualization, which can compute
     * the bounding box and draw the projection state in an OpenGL context.)"
);

int GLProjectionMatrixModelClass = assist::gl::VisualFactory::RegisterClass()
.add_gl<GLProjectionMatrix , GLProjectionMatrix::VisualModel >();

}
