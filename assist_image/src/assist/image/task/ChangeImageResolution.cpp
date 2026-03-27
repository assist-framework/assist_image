#include <assist/image/task/ChangeImageResolution.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ChangeImageResolutionClass = core::ObjectFactory::RegisterObject()
.add<ChangeImageResolution>(R"(* The `ChangeImageResolution` node rescales an input image to a target
   * resolution using bilinear interpolation. It reacts to modifications or
   * validation events on the input image or resolution and produces a resized
   * `BufferImageData` with preserved channel structure.)"
);

}
