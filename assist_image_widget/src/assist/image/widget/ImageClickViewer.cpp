#include <assist/image/widget/ImageClickViewer.h>
#include <assist/core/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageClickViewerClass = core::RegisterObject("ImageClickViewer")
        .add<ImageClickViewer>();
int ImageClickViewerWidget =visual::CustomGUIFactory::RegisterClass()
        .add<ImageClickViewer::ImageClickViewerWidget>("ImageClickViewerWidget");
}
