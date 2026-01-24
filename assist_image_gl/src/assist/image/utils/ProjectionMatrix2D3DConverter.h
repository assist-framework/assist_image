#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/type/Mat.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::image::utils {

/*!
 * \class ProjectionMatrix2D3DConverter
 * \brief Converts 2D positions to 3D using image corners and resolution
 */
class ProjectionMatrix2D3DConverter : public core::SimpleTaskNode
                                    , public core::TaskRequirement_Connected
                                    , public core::TaskRequirement_DataValid
                                    , public core::TaskInput_OnModification
                                    , public core::TaskInput_OnTaskValidation {
public:
    typedef Mat3x3d ImagePosition;

    core::DataLinkIn<std::vector<Vec2i>> d_input;
    core::DataLinkOut<std::vector<Vector3>> d_output;
    core::DataLinkIn<Vec2u> d_resolution;
    core::DataLinkIn<image::CornersData> d_corners;

    ProjectionMatrix2D3DConverter()
        : d_input(_init("input", "Input 2D positions"))
        , d_output(_init("output", "Output 3D positions"))
        , d_resolution(_init("resolution", "Resolution of the image"))
        , d_corners(_init("corners", "Corners of the image in 3D space"))
    {
        addRequirementsConnected({&d_input, &d_output, &d_resolution, &d_corners});
        addRequirementsDataValid({&d_corners});
        addInputModification({&d_input, &d_resolution, &d_corners});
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
        Vector3 C = d_corners.getValue().getP00();
        Vector3 X = d_corners.getValue().getX();
        Vector3 Y = d_corners.getValue().getY();

        double w = d_resolution.getValue()[0];
        double h = d_resolution.getValue()[1];

        const auto& in = d_input.getValue();
        auto& out = d_output.beginEdit();

        out.clear();
        for (const auto& pt : in) {
            double x = pt[0];
            double y = pt[1];
            out.push_back(C + X * (x / w) + Y * (y / h));
        }

        d_output.endEdit();
    }
};

} // namespace assist::image::utils
