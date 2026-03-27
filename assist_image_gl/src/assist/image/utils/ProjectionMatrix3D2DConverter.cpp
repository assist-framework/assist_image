#include <assist/image/utils/ProjectionMatrix3D2DConverter.h>

namespace assist::image::utils {

int ProjectionMatrix3D2DConverterClass = core::ObjectFactory::RegisterObject()
.add<OpenCV3D2DConverter>(R"(* The `OpenCV3D2DConverter` component maps 3D positions to 2D pixel coordinates
     * using an input projection matrix. It takes a vector of 3D points and outputs
     * the corresponding 2D positions, updating whenever the input points or projection
     * matrix changes.)"
);

}
