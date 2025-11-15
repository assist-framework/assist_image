#include <assist/image/task/VolumicImageSelector.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int VolumicImageSelectorClass = core::RegisterObject()
.add_task<VolumicImageSelector>(R"(* The `VolumicImageSelector` node outputs a single 2D slice from a volumetric
   * image input based on a user-specified ID. The ID parameter is clamped to the
   * available slice range and selecting a slice automatically updates the output
   * image for any modifications, validations, or parameter changes.)"
);

}
