#include <ros2/image/gl/GLImageRendering.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image::gl {

int regglrenderingWidgets = flow::RegisterObject("GLImageRendering")
.add<GLImageRendering>()
;

}
