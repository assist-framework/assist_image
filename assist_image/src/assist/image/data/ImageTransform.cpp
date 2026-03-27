#include <assist/image/data/ImageTransform.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image {

int ImageTransformClass = core::ObjectFactory::RegisterData()
.add<ImageTransform>(R"(* The `ImageTransform` class encapsulates a 3D transformation for an image or object,
   * including translation (position), scaling, and rotation (orientation). It provides
   * simple getter and setter methods to manipulate or retrieve the position vector,
   * scale vector, and orientation quaternion, enabling consistent geometric transformations
   * within a 3D space or image processing pipeline.)");


}

