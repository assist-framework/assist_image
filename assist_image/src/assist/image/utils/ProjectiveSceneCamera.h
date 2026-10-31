#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::image::utils {

// Scene identity for a calibrated camera. Rendering belongs to assist_image_gl.
class ProjectiveSceneCamera : public core::AssistNode {
public:
    core::DataLinkIn<image::ProjectionMatrixData> d_projection;
    core::Params<image::ProjectionMatrixData> d_projectionAtLoad;
    core::DataLinkIn<Vec2u> d_resolution;
    core::Params<double> d_zNear;
    core::Params<double> d_zFar;

    ProjectiveSceneCamera()
        : d_projection(_init("projection", "Calibrated projection matrix"))
        , d_projectionAtLoad(_init("projectionAtLoad", "Calibration available before scene animation"))
        , d_resolution(_init("resolution", "Image resolution"))
        , d_zNear(_init(0.001, "zNear", "Near clipping distance"))
        , d_zFar(_init(10.0, "zFar", "Far clipping distance"))
    {}
};

}
