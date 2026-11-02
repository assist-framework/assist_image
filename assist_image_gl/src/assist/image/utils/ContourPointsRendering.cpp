#include <assist/image/utils/ContourPointsRendering.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {
int ContourPointsRenderingGLClass = assist::gl::OpenglFactory::RegisterGL()
    .add<ContourPointsRenderingGL>();
} // namespace assist::image::utils
