#include <assist/image/task/ImageInsight.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageInsightClass = core::ObjectFactory::RegisterObject()
.add<ImageInsight>(R"(* The `ImageInsight` node extracts basic metadata from an input image,
   * providing its voxel resolution (X=width, Y=height, Z=number of slices) and
   * channel count. Z is deliberately kept separate from the storage
   * depth/bytes-per-channel metadata. This information can be used downstream for processing or validation
   * within the task graph.)"
);

}
