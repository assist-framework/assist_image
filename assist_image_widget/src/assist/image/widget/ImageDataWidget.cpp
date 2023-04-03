#include <assist/image/widget/ImageDataWidget.h>
#include <assist/core/visual/widget/WidgetFactory.h>
#include <assist/image/data/ImageData.h>

namespace assist::image {

int imageWidgets = visual::WidgetFactory::RegisterClass()
.add<core::DataNode<assist::image::BufferImageData>, ImageDataWidget<assist::image::BufferImageData> >()
        ;

}
