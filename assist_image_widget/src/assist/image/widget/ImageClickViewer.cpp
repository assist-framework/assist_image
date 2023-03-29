#include <assist/image/widget/ImageClickViewer.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageClickViewerClass = core::RegisterObject("ImageClickViewer")
        .add<ImageClickViewer>();

}
