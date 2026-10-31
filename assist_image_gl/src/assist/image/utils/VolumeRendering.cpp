#include <assist/image/utils/VolumeRendering.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {

int VolumeRenderingGLClass = assist::gl::OpenglFactory::RegisterGL()
.add<VolumeRenderingGL>();

} // namespace assist::image::utils
