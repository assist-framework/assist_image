#include <assist/image/task/FreezeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/image/data/ImageData.h>


namespace assist::image {

int FreezeDataVec3d = core::RegisterObject("FreezeDataVec3d")
.add_task<FreezeData<Vec3d>>();

int FreezeDataImageData = core::RegisterObject("FreezeDataImageData")
.add_task<FreezeData<BaseImageData>>();

}
