#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/DataNode.h>

namespace assist::image {


int OpenProjectionDataClass = core::RegisterObject("ProjectionData")
.add_data<IntrinsicMatrixData >()
.add_data<CornersData >()
.add_data<ProjectionMatrixData >();


}

