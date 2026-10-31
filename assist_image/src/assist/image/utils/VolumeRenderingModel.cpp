#include <assist/image/utils/VolumeRenderingModel.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {
int VolumeRenderingClass = core::ObjectFactory::RegisterObject()
    .add<VolumeRendering>("Displays a DICOM-aligned scalar volume and orthogonal cut planes.");
}
