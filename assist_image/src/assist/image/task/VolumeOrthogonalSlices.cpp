#include <assist/image/task/VolumeOrthogonalSlices.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumeOrthogonalSlicesClass = core::ObjectFactory::RegisterObject()
.add<VolumeOrthogonalSlices>(R"(* Extracts the three standard orthogonal views of a
volumetric image. The input convention is X=width, Y=height and Z=volumeDepth;
indices are zero-based and ordered X=sagittal, Y=coronal, Z=axial.)");

} // namespace assist::image
