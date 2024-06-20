#include <assist/image/streamer/OpenGlStreamer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::streamer {

int OpenGlStreamerClass = core::RegisterObject("OpenCVImageStreamer")
.add_task<OpenGlStreamer>();

}
