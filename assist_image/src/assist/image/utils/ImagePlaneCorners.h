#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/type/Vec.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::image::utils {

/** Builds the quadrilateral expected by TextureRendering.
 * Center and dimensions are in world units, orientation is an xyzw
 * quaternion. This node is a native visual geometry producer and does not
 * depend on OpenCV or SOFA.
 */
class ImagePlaneCorners final : public core::SimpleTaskNode,
                                public core::TaskInput_OnModification,
                                public core::TaskInput_OnTaskValidation {
public:
    core::Params<Vec3d> p_center;
    core::Params<Vec2d> p_size;
    core::Params<Vec4d> p_orientation;

    ~ImagePlaneCorners() override {
        get_modification_policy().delInput(&p_center);
        get_modification_policy().delInput(&p_size);
        get_modification_policy().delInput(&p_orientation);
    }
    core::DataOut<CornersData> d_corners;

    ImagePlaneCorners();
    void on_modification(core::TaskEvent_Modification*) override;
    void on_validation(core::TaskEvent_TaskValidation*) override;
    void execute();
    static const char* getDescription() {
        return "Compute native image-plane corners from a center, dimensions and quaternion";
    }
};

} // namespace assist::image::utils
