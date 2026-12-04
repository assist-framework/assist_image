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
        Vec3d C = d_corners.getValue().getP00();
        Vec3d X = d_corners.getValue().getX();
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

// The original OpenCV3D2DConverter publishes subpixel (double) coordinates.
// Keep them continuous when placing projected markers on the image plane;
// the integer-pixel converter above remains unchanged for existing graphs.
class ProjectionMatrix2D3DConverterVec2d : public core::SimpleTaskNode
                                          , public core::TaskRequirement_Connected
                                          , public core::TaskRequirement_DataValid
                                          , public core::TaskInput_OnModification
                                          , public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<std::vector<Vec2d>> d_input;
    core::DataLinkOut<std::vector<Vector3>> d_output;
    core::DataLinkIn<Vec2u> d_resolution;
    core::DataLinkIn<image::CornersData> d_corners;

    ProjectionMatrix2D3DConverterVec2d()
        : d_input(_init("input", "Subpixel 2D positions"))
        , d_output(_init("output", "3D positions on the image plane"))
        , d_resolution(_init("resolution", "Image resolution"))
        , d_corners(_init("corners", "World-space image-plane corners")) {
        addRequirementsConnected({&d_input, &d_output, &d_resolution, &d_corners});
        addRequirementsDataValid({&d_corners});
        addInputModification({&d_input, &d_resolution, &d_corners});
    }

    ~ProjectionMatrix2D3DConverterVec2d() override {
        auto& policy = get_modification_policy();
        policy.delInput(&d_input);
        policy.delInput(&d_resolution);
        policy.delInput(&d_corners);
    }

    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }

private:
    void execute() {
        const Vec3d C = d_corners.getValue().getP00();
        const Vec3d X = d_corners.getValue().getX();
        const Vec3d Y = d_corners.getValue().getY();
        const auto resolution = d_resolution.getValue();
        const double w = resolution[0];
        const double h = resolution[1];
        auto& out = d_output.beginEdit();
        out.clear();
        if (w > 0.0 && h > 0.0) {
            for (const auto& pixel : d_input.getValue())
                out.push_back(C + X * (pixel[0] / w) + Y * (pixel[1] / h));
        }
        d_output.endEdit();
    }
};

} // namespace assist::image::utils
