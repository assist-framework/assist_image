#pragma once

#include <assist/image/utils/ContourPointsRenderingModel.h>
#include <assist/gl/visual/OpenglFactory.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <algorithm>

namespace assist::image::utils {

class ContourPointsRenderingGL : public assist::gl::VisualModel<ContourPointsRendering> {
public:
    explicit ContourPointsRenderingGL(ContourPointsRendering* model)
        : assist::gl::VisualModel<ContourPointsRendering>(model) {}

    void computeBBox(assist::gl::BoundingBox& bbox) override {
        if (!getThis()->d_points.isConnected()) return;
        for (const auto& point : getThis()->d_points.getValue()) bbox.include(point);
    }

    void draw(gl::VisualFlags*) override {
        if (getThis()->p_color.getValue()[3] >= 1.0) drawPoints();
    }

    void drawTransparent(gl::VisualFlags*) override {
        if (getThis()->p_color.getValue()[3] < 1.0) drawPoints();
    }

private:
    void drawPoints() {
        if (!getThis()->d_points.isConnected()) return;
        const auto& points = getThis()->d_points.getValue();
        if (points.empty()) return;
        const auto& color = getThis()->p_color.getValue();
        glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT | GL_POINT_BIT | GL_DEPTH_BUFFER_BIT | GL_COLOR_BUFFER_BIT);
        glDisable(GL_LIGHTING);
        glEnable(GL_DEPTH_TEST);
        if (color[3] < 1.0) {
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        }
        glPointSize(static_cast<GLfloat>(std::max(1.0, getThis()->p_pointSize.getValue())));
        glColor4d(color[0], color[1], color[2], color[3]);
        glBegin(GL_POINTS);
        for (const auto& point : points) glVertex3d(point[0], point[1], point[2]);
        glEnd();
        glPopAttrib();
    }
};

} // namespace assist::image::utils
