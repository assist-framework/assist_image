#pragma once

#include <assist/image/data/ProjectionTypes.h>
#include <assist/image/data/ImageData.h>

#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/TaskNode.h>
#include <assist/gl/visual/VisualModel.h>
#include <assist/core/model/TaskPolicy.h>
#include <GL/glew.h>
#include <GL/gl.h>

namespace assist::image::utils {

class GLProjectionMatrix : public core::TaskNode {
public:

    class VisualModel : public assist::gl::VisualModel<GLProjectionMatrix> {
    public:

        void computeBBox(assist::gl::BoundingBox & /*bbox*/) override {}

        void draw(assist::gl::BaseCamera * ) override {
            GLProjectionMatrix * obj = getThis();

            GLint viewport[4];
            glGetIntegerv(GL_VIEWPORT, viewport);

            obj->d_resolution.setValue(Vec2u( viewport[2], viewport[3]));

            Mat4x4d mvm;
    //        double m_projmatrix[16];

    //        glGetDoublev(GL_MODELVIEW_MATRIX,mvm.ptr());
            glGetDoublev(GL_PROJECTION_MATRIX,mvm.ptr());


            ProjectionMatrixData P(mvm);
            Mat3x3d cvK;
            Mat3x3d Rcam;
            Vector3 Pcam;
            P.decompose(Pcam,Rcam,cvK);
            IntrinsicMatrixData IM(cvK);
            Quat quat;
            quat.fromMatrix(Rcam);
            quat *= Quat(Vector3(0, 1, 0), -M_PI) * Quat(Vector3(0, 0, 1), -M_PI);
            ExtrinsicMatrixData EM(Pcam,quat);
            ProjectionMatrixData new_P(IM, EM);

            obj->d_projectionMatrix.setValue(new_P);
        }

    };

    core::DataOut<Vec2u> d_resolution;
    core::DataOut<image::ProjectionMatrixData> d_projectionMatrix;

    GLProjectionMatrix()
    : d_resolution(initData(&d_resolution,"resolution","Resolution of the image"))
    , d_projectionMatrix(initData(&d_projectionMatrix,"projectionMatrix", "Projection Matrix"))
    {}

};




}
