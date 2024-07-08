#include <assist/image/widget/ImageDataWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/image/data/ImageData.h>

namespace assist::image {

int imageWidgets = visual::WidgetFactory::RegisterClass()
.add_data_widget<assist::image::BufferImageData, ImageDataWidget<assist::image::BufferImageData> >();

}
