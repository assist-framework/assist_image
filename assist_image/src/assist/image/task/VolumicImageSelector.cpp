#include <assist/image/task/VolumicImageSelector.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumicImageSelectorClass = core::ObjectFactory::RegisterObject()
.add<VolumicImageSelector>(R"(* Legacy-compatible volume slice selector. The historical class name is kept so
   * existing scenes continue to load, but the component selects an axial Z slice
   * from a volume whose axes are X=width, Y=height, Z=volumeDepth. New code that
   * needs axial/coronal/sagittal views should prefer VolumeOrthogonalSlices.)"
);

}
