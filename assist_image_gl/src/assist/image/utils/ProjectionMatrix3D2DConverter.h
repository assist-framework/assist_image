#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::image::utils {

/*!
 * \class OpenCV3D2DConverter
 * \brief Converts 3D positions to 2D pixel coordinates using a projection matrix
 */
class OpenCV3D2DConverter : public core::SimpleTaskNode
                          , public core::TaskRequirement_Connected
                          , public core::TaskInput_OnModification
                          , public core::TaskInput_OnTaskValidation {
public:
    typedef Mat3x3d ImagePosition;

    core::DataLinkIn<std::vector<Vector3>> d_input;
    core::DataLinkOut<std::vector<Vec2i>> d_output;
    core::DataLinkIn<image::ProjectionMatrixData> d_projectionMatrix;

    OpenCV3D2DConverter()
        : d_input(_init("input", "Input 3D positions"))
        , d_output(_init("output", "Output 2D pixel positions"))
        , d_projectionMatrix(_init("projectionMatrix", "Projection matrix for 3D->2D conversion"))
    {
        addRequirementsConnected({&d_input, &d_output, &d_projectionMatrix});
        addInputModification({&d_input, &d_projectionMatrix});
    }

protected:
    void on_modification(core::TaskEvent_Modification *) override {
        execute();
    }

    void on_validation(core::TaskEvent_TaskValidation *) override {
        execute();
    }

private:
    void execute() {
        const auto& in = d_input.getValue();
        auto& out = d_output.beginEdit();
        const auto& P = d_projectionMatrix.getValue();

        out.clear();
        for (const auto& pos : in) {
            out.push_back(P.get2DFrom3DPosition(pos));
        }

        d_output.endEdit();
    }
};

} // namespace assist::image::utils
