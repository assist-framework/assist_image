#include <ros2/image/ImageClickViewer.h>
#include <ros2/flow/ObjectFactory.h>

namespace ros2::image {

int ImageClickViewerClass = flow::RegisterObject("ImageClickViewer")
        .add<ImageClickViewer>();

}
