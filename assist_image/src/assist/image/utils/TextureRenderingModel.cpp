#include <assist/image/utils/TextureRenderingModel.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int TextureRenderingClass = core::ObjectFactory::RegisterObject()
.add<TextureRendering>("Renders a 2D image on a world-space quadrilateral when a visual backend is available.");

}
