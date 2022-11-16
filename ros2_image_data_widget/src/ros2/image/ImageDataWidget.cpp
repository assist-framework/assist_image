#include <ros2/image/ImageDataWidget.h>
#include <ros2/flow/visual/WidgetFactory.h>
#include <ros2/image/ImageData.h>

namespace ros2::flow::visual {

int imageWidgets = WidgetFactory::RegisterClass()
.add<flow::DataNode<ros2::image::BaseImageData>, ImageDataWidget<ros2::image::BaseImageData> >()
.add<flow::DataNode<ros2::image::BufferImageData>, ImageDataWidget<ros2::image::BufferImageData> >()
        ;

}
