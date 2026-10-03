#include <assist/image/utils/VolumeRendering.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {

int VolumeRenderingClass = core::ObjectFactory::RegisterObject()
.add<VolumeRendering>(R"(* Displays a volumetric ASSIST image using alpha-composited
3D-texture slices and optional axial, coronal and sagittal cut planes. The volume
uses X=width, Y=height, Z=volumeDepth; placement is defined by origin, spacing and
Euler rotation, while cut-plane positions are normalized to [0,1].)");

int VolumeRenderingGLClass = assist::gl::OpenglFactory::RegisterGL()
.add<VolumeRenderingGL>();

} // namespace assist::image::utils
