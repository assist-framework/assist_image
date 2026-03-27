#include <assist/core/ObjectFactory.h>
#include <assist/image/task/ImageExport.h>

namespace assist::image {

int ImageExportClass = core::ObjectFactory::RegisterObject()
.add<ImageExport>(R"(* The `ImageExport` node exports a 2D input image to a specified file path
   * in PGM (grayscale) or PPM (RGB) format when a scheduler signal is received.
   * It handles 8-bit single-slice images and ensures the file is saved only
   * once per unique path to avoid redundant writes.)"
);

}
