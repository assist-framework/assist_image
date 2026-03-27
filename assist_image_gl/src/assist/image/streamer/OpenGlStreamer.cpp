#include <assist/image/streamer/OpenGlStreamer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::streamer {

int OpenGlStreamerClass = core::ObjectFactory::RegisterObject()
.add<OpenGlStreamer>(R"(* The `OpenGlStreamer` component renders an OpenGL scene to an offscreen framebuffer
     * and outputs the resulting image as a `BufferImageData`. It allows configuring
     * the camera, resolution, and near/far planes. Optionally, the image can be vertically
     * flipped. The task is triggered by a scheduler signal and handles the full
     * OpenGL context initialization, rendering, and image readback.)"
);

}
