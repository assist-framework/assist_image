#include <assist/image/utils/TextureRendering.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/VisualFactory.h>

namespace assist::image::utils {

int TextureRenderingClass = core::RegisterObject()
.add_task<TextureRendering>(R"(* The `TextureRendering` component prepares an input image for rendering by
     * applying corner positioning, optional channel order (BGR), and vertical flipping.
     * It outputs a texture-ready image for OpenGL visualization. The task reacts
     * to modifications in input parameters to update the rendered texture.)"
);

int TextureRenderingGLClass = assist::gl::VisualFactory::RegisterClass()
.add_gl<TextureRendering ,TextureRenderingGL >();

}

