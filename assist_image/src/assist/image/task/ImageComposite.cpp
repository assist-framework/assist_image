#include <assist/image/task/ImageComposite.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageCompositeClass = core::ObjectFactory::RegisterObject()
.add<ImageComposite>(R"(* The `ImageComposite` task builds a mosaic image from a list of input images.
   * Images are arranged in rows according to a user-defined number of images
   * per line. The node computes the maximal dimensions within each column and
   * row, allocates a large output buffer, and copies each image into its proper
   * location to generate a composite grid.)"
);

}
