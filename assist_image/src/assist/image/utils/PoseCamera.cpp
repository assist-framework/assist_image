#include <assist/image/utils/PoseCamera.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int PoseCameraClass = core::ObjectFactory::RegisterObject()
    .add<utils::PoseCamera>("Camera carried by a moving Rigid3d pose (local +Z view, +Y up), selectable in the ASSIST OpenGL viewer");

}
