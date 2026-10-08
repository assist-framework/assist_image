#include <assist/image/utils/TextureRendering.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {

int TextureRenderingGLClass = assist::gl::OpenglFactory::RegisterGL()
.add<TextureRenderingGL>();

} // namespace assist::image::utils
