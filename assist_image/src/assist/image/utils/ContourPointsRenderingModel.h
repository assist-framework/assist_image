#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <vector>

namespace assist::image::utils {

// Display patient-space contour points without taking ownership of their data.
class ContourPointsRendering : public core::AssistNode {
public:
    core::DataLinkIn<std::vector<Vec3d>> d_points;
    core::Params<Vec4d> p_color;
    core::Params<double> p_pointSize;

    ContourPointsRendering()
        : d_points(_init("points", "World-space contour points"))
        , p_color(_init(Vec4d(1.0, 0.0, 0.0, 1.0), "color", "RGBA color"))
        , p_pointSize(_init(4.0, "point_size", "OpenGL point diameter in pixels"))
    {}
};

} // namespace assist::image::utils
