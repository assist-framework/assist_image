#include <assist/image/widget/ImageDataWidget.h>
#include <assist/visual/widget/WidgetFactory.h>
#include <assist/image/data/ImageData.h>

namespace assist::image {

int imageWidgets = visual::WidgetFactory::RegisterWidget()
.add<ImageDataWidget<assist::image::BufferImageData> >();

}
