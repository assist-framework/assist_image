#include <assist/core/ObjectFactory.h>
#include <assist/image/task/ImageExport.h>

namespace assist::image {

int ImageExportClass = core::RegisterObject("ImageExport")
.add_task<ImageExport>();

}