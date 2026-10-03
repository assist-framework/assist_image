#include <assist/image/task/VolumicImageStreamer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumicImageStreamerClass = core::ObjectFactory::RegisterObject()
.add<VolumicImageStreamer>(R"(* Legacy-compatible volume slice streamer. The historical class name is kept for
   * scene compatibility. It streams axial Z slices from a volume using
   * X=width, Y=height and Z=volumeDepth. For explicit orthogonal anatomical views,
   * prefer VolumeOrthogonalSlices.)"
);

}
