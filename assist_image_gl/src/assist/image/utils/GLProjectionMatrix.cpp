#include <assist/image/utils/GLProjectionMatrix.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::image::utils {

int GLProjectionMatrixClass = core::RegisterObject("GLProjectionMatrix")
.add_task<GLProjectionMatrix>();

int GLProjectionMatrixModelClass = assist::gl::VisualFactory::RegisterClass()
.add_gl<GLProjectionMatrix , GLProjectionMatrix::VisualModel >();

}
