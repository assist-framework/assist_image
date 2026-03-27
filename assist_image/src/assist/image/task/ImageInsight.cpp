#include <assist/image/task/ImageInsight.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageInsightClass = core::ObjectFactory::RegisterObject()
.add<ImageInsight>(R"(* The `ImageInsight` node extracts basic metadata from an input image,
   * providing its resolution (width, height, depth) and number of channels.
   * This information can be used downstream for processing or validation
   * within the task graph.)"
);

}
