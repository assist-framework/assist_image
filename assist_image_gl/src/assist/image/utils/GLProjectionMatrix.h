#pragma once

#include <assist/image/data/ProjectionTypes.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/gl/visual/VisualFactory.h>
#include <GL/glew.h>
#include <GL/gl.h>

namespace assist::image::utils {

class GLProjectionMatrix : public core::AssistNode
{
public:

    class VisualModel : public assist::gl::VisualModel<GLProjectionMatrix> {
    public:

        VisualModel(GLProjectionMatrix * p,BaseVisualModel * parent)
        : assist::gl::VisualModel<GLProjectionMatrix>(p,parent) {}

        void computeBBox(assist::gl::BoundingBox & /*bbox*/) override {}

        void draw(const gl::DisplayFlag *) override {
            GLProjectionMatrix * obj = getThis();
            GLint viewport[4];
            glGetIntegerv(GL_VIEWPORT, viewport);
            obj->d_resolution.setValue(Vec2u(viewport[2], viewport[3]));

            Mat4x4d mvm;
            glGetDoublev(GL_MODELVIEW_MATRIX, mvm.ptr());
            obj->d_projectionMatrix.setValue(mvm);
        }
    };

    core::DataOut<Vec2u> d_resolution;
    core::DataOut<image::ProjectionMatrixData> d_projectionMatrix;

    GLProjectionMatrix()
        : d_resolution(_init("resolution", "Resolution of the viewport"))
        , d_projectionMatrix(_init("projectionMatrix", "Computed projection matrix"))
    {
    }
};

} // namespace assist::image::utils
