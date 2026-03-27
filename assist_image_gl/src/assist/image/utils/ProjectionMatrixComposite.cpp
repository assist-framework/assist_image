#include <assist/image/utils/ProjectionMatrixComposite.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int ProjectionMatrixCompositeClass = core::ObjectFactory::RegisterObject()
.add<ProjectionMatrixComposite>(R"(* The `ProjectionMatrixComposite` component combines intrinsic and extrinsic camera matrices
     * to compute the full projection matrix used for 2D-to-3D and 3D-to-2D transformations.
     * This node outputs a `ProjectionMatrixData` object representing the camera's ModelView transformation.)"
);

}
