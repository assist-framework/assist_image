#include <ros2/image/qt/QtGLImageRendering.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image::gl {

int regglrenderingWidgets = flow::RegisterObject("QtGLImageRendering")
.add<QtGLImageRendering>()
;

}
