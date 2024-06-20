#include <assist/image/utils/ProjectionMatrix3D2DConverter.h>

namespace assist::image::utils {

int ProjectionMatrix3D2DConverterClass = core::RegisterObject("OpenCV3D2DConverter")
.add_task<OpenCV3D2DConverter>();

}
