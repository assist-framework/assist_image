#include <ros2/image/qt/ImageWidget.h>
#include <ros2/flow/qt/DataWidgetFactory.h>

namespace ros2::image::qt {

int regimageWidgets = flow::qt::DataWidgetFactory::RegisterClass()
.add<Data<ImageData> , QImageWidget>()
;

}
