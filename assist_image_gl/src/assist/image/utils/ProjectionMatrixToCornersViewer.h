#pragma once

#include <assist/image/utils/ProjectionMatrixToCorners.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/visual/DrawTool.h>

namespace assist::image::utils {

class ProjectionMatrixToCornersViewer : public assist::gl::VisualModel<ProjectionMatrixToCorners> {
public:
    core::Params<bool> d_activated;
    core::Params<Vec4d> d_drawcolor;

    ProjectionMatrixToCornersViewer(ProjectionMatrixToCorners * r)
    : assist::gl::VisualModel<ProjectionMatrixToCorners>(r)
    , d_activated(_init(true, "activated", "Enable drawing of image corners"))
    , d_drawcolor(_init(Vec4d(1.0f, 1.0f, 1.0f, 1.0f), "drawcolor", "Color for drawing"))
    {}

    void computeBBox(assist::gl::BoundingBox & bbox) override {
        if (!d_activated.getValue()) return;
        const auto & C = getThis()->d_corners.getValue().getP00();
        const auto & X = getThis()->d_corners.getValue().getX();
        const auto & Y = getThis()->d_corners.getValue().getY();

        bbox.include(C);
        bbox.include(C+X);
        bbox.include(C+X+Y);
        bbox.include(C+Y);
    }

    void draw(gl::VisualFlags *) override {
        if (!d_activated.getValue() || !getThis()->d_drawCamera.getValue() || !getThis()->d_projectionMatrix.isConnected())
            return;

        const auto & M = getThis()->d_projectionMatrix.getValue();

        Mat3x3d cvK, Rcam;
        Vec3d Pcam;
        M.decompose(Pcam,Rcam,cvK);

        Vec3d origin = getThis()->d_corners.getValue().getP00();
        const auto & X = getThis()->d_corners.getValue().getX();
        const auto & Y = getThis()->d_corners.getValue().getY();

        assist::gl::DrawTool draw_tool;
        Vec4f color = d_drawcolor.getValue();

        draw_tool.drawLine(Pcam, origin, color);
        draw_tool.drawLine(Pcam, origin+X, color);
        draw_tool.drawLine(Pcam, origin+Y, color);
        draw_tool.drawLine(Pcam, origin+X+Y, color);
    }
};

} // namespace assist::image::utils
