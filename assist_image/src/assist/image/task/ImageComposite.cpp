#include <assist/image/task/ImageComposite.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageCompositeClass = core::RegisterObject("ImageComposite")
.add_task<ImageComposite>();

}
