#include <assist/image/task/VolumicImageStreamer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumicImageStreamerClass = core::ObjectFactory::RegisterObject()
.add<VolumicImageStreamer>(R"(* The `VolumicImageStreamer` node extracts 2D slices from a volumetric input
   * image. It iterates through a configurable range of slice indices, wraps
   * around when reaching the end, and outputs each slice as a 2D image on
   * scheduler signals, modification events, or validation triggers.)"
);

}
