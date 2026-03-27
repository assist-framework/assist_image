#include <assist/image/widget/ImageClickViewer.h>
#include <assist/visual/custom_gui/CustomGUIFactory.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageClickViewerClass = core::ObjectFactory::RegisterObject()
.add<ImageClickViewer>(R"(* The `ImageClickViewer` component displays an input image and allows the user
     * to interactively click points on it. It maintains a list of clicked points,
     * renders crosses for visual feedback, supports point deletion, and outputs
     * the clicked points vector. It reacts to modifications in the image or cross
     * size and updates the display accordingly.)"
);

int ImageClickViewerWidget = visual::CustomGUIFactory::RegisterClass()
.add<ImageClickViewer::ImageClickViewerWidget>("ImageClickViewerWidget");

}
