#include <assist/image/task/ImageInsight.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageInsightClass = core::RegisterObject("ImageInsight")
        .add<ImageInsight>();

}
