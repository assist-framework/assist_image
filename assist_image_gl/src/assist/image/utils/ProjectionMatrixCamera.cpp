#include <assist/image/utils/ProjectionMatrixCamera.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int ProjectionMatrixCameraClass = core::ObjectFactory::RegisterObject()
.add<ProjectionMatrixCamera>(R"(* The `ProjectionMatrixCamera` component creates a camera that uses an input
     * projection matrix and viewport resolution to compute OpenGL model-view
     * and projection matrices. It supports updating matrices when inputs or
     * parameters change, maintains aspect ratio, and allows retrieving the
     * camera position and orientation for rendering purposes.)"
);

}

