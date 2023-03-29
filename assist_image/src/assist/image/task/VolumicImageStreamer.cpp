#include <assist/image/task/VolumicImageStreamer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumicImageStreamerClass = core::RegisterObject("VolumicImageStreamer")
        .add<VolumicImageStreamer>();

}
