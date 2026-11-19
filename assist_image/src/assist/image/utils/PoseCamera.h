#pragma once

#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RigidTypes.h>

namespace assist::image::utils {

// Scene camera carried by a moving pose (for instance the tip of an endoscope), selectable in the ASSIST
// OpenGL viewer. Rendering belongs to assist_image_gl. Same convention as the ultrasound probe and the X-ray
// source: centre = eye, local +Z = viewing direction, local +Y = up.
class PoseCamera : public core::AssistNode {
public:
    core::DataIn<assist::Rigid3d> d_pose;
    core::Params<double> d_fovy;
    core::Params<double> d_zNear;
    core::Params<double> d_zFar;
    core::Params<std::string> d_hide;
    core::Params<Vec3d> d_world_up;

    PoseCamera()
        : d_pose(_init("pose", "World pose of the camera: centre = eye, local +Z = viewing direction, local +Y = up"))
        , d_fovy(_init(70.0, "fovy", "Vertical field of view (degrees)"))
        , d_zNear(_init(0.5, "zNear", "Near clipping distance"))
        , d_zFar(_init(500.0, "zFar", "Far clipping distance"))
        , d_hide(_init(std::string(), "hide", "Visual categories not drawn in a view looking through this camera (separated by spaces or commas)"))
        , d_world_up(_init(Vec3d(0, 0, 0), "world_up", "Up of the image in the world, kept whatever the roll of the pose (0 0 0: local +Y of the pose)"))
    {}
};

}
