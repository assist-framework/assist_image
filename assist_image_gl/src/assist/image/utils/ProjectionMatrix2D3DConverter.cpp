#include <assist/image/utils/ProjectionMatrix2D3DConverter.h>

namespace assist::image::utils {

int ProjectionMatrix2D3DConverterClass = core::ObjectFactory::RegisterObject()
.add<ProjectionMatrix2D3DConverter>(R"(* The `ProjectionMatrix2D3DConverter` component converts 2D pixel positions from
     * an input image into 3D coordinates using the defined image corners and resolution.
     * It outputs a vector of 3D points and reacts to modifications in the input positions,
     * image resolution, or corner data to update the 3D coordinates dynamically.)"
);

int ProjectionMatrix2D3DConverterVec2dClass = core::ObjectFactory::RegisterObject()
    .add<ProjectionMatrix2D3DConverterVec2d>(
        "Place subpixel camera coordinates on a world-space image plane without rounding");

}
