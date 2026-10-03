#include <assist/image/utils/TextureRendering.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {

int TextureRenderingClass = core::ObjectFactory::RegisterObject()
.add<TextureRendering>(R"(* Renders a 2D image on the quadrilateral supplied as
assist::image::CornersData. Scalar float and 16-bit images can be normalized for
display without modifying the underlying image data; this makes raw simulation
outputs such as gVirtualXRay energy fluence directly visible.)");

int TextureRenderingGLClass = assist::gl::OpenglFactory::RegisterGL()
.add<TextureRenderingGL>();

} // namespace assist::image::utils
