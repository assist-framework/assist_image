#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/model/TaskEvent.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>
#include <assist/gl/GLContext.h>

namespace assist::image::utils {


class ProjectionMatrixCamera : public assist::core::TaskNode, public assist::gl::BaseCamera  {
public:

    Params<double> d_zNear, d_zFar;
    Params<bool> d_keepRatio;

    DataLinkIn<image::ProjectionMatrixData> d_projection;
    DataLinkIn<Vec2u> d_resolution;

    ProjectionMatrixCamera()
    : d_zNear(TaskNode::initParams(&d_zNear,1.00, "drawzNear", "zNear in opengl rendering"))
    , d_zFar(TaskNode::initParams(&d_zFar,1000.00, "drawzFar", "zFar in opengl rendering"))
    , d_keepRatio(TaskNode::initParams(&d_keepRatio,true,"keepRatio", "Resolution of the image"))
    , d_projection(initLink(&d_projection,"projection","Link to projection matrix"))
    , d_resolution(initLink(&d_resolution,"resolution", "Resolution of the image"))
    {
        installTask("updateOpenGLMatrices", std::bind(&ProjectionMatrixCamera::updateOpenGLMatrices,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_resolution,&d_projection}))
        .addInputs(core::TaskInput_OnModification::create({&d_resolution,&d_projection}))
        .addInputs(core::TaskInput_OnTaskValidation::create());

        auto update = [=](core::TaskEvent_Modification*) {
            this->updateOpenGLMatrices(NULL);
        };

        d_zNear.signal_modification.add_callback(update);
        d_zFar.signal_modification.add_callback(update);
    }

    std::string getClassName() const override { return "ProjectionCamera"; }

    const char * getName() const override { return assist::core::TaskNode::getName(); };

    void updateOpenGLMatrices(core::TaskEvent *) {
        decompose(d_projection.getValue());
    }

//    void postDrawScene() {
//        glMatrixMode(GL_PROJECTION);
//        glPopMatrix();
//        glMatrixMode(GL_MODELVIEW);
//        glPopMatrix();
//    }

    void rebuild_projection_opengl(unsigned w,unsigned h) {
        image::ProjectionMatrixData::build_opengl_projection_matrix(cvK,
                                                             getProjectionMatrix(),
                                                             w,h,
                                                             d_zNear.getValue(),
                                                             d_zFar.getValue());
    }

    void rebuild_modelview_opengl() {
        image::ProjectionMatrixData::build_opengl_modelview_matrix(Pcam,Rcam,
                                                            getModelViewMatrix());
    }

    void decompose(const image::ProjectionMatrixData & m) {
        m.decompose(Pcam,Rcam,cvK);
        rebuild_modelview_opengl();
        rebuild_projection_opengl(d_resolution.getValue()[0],d_resolution.getValue()[1]);
    }

    Quat getOrientation() const {
        Quat q;
        q.fromMatrix(Rcam);
        return q;
    }

    virtual Vector3 getPosition() const {
        return Pcam;
    }

//    virtual void setOrientation(const Quat & ) override {}

//    virtual void setPosition(const Vector3 &) override {}

    virtual void resetCamera() override {}

    virtual void window_size_changed(int /*x*/, int /*y*/) override {}

    void renderCamera(unsigned /*width*/,unsigned /*height*/) override {
//        std::cout << "RENDER PROJECTION : P = " << Pcam << " R = " << Rcam << std::endl;
//        std::cout << "K : " << cvK << std::endl;
//        std::cout << "PROJ : " << m_projmatrix << std::endl;
//        std::cout << "VIEW : " << m_viewmatrix << std::endl;


//        if(d_keepRatio.getValue())
//        {
//            double camera_ratio = ((double) d_resolution.getValue()[0]) / d_resolution.getValue()[1];
//            double text_ratio = width / height;

//            if (text_ratio > camera_ratio)
//            {
//                width = height * camera_ratio;
//            }
//            else
//            {
//                height = width / camera_ratio;
//            }
//        }

//        glViewport(0, 0, width,height);
//        rebuild_projection_opengl(d_resolution.getValue()[0],d_resolution.getValue()[1]);
//        rebuild_projection_opengl(width,height);


//        ///////////////////////// K3
//        glMatrixMode(GL_PROJECTION);
//        glPushMatrix();
//        glLoadIdentity();
//        glMultMatrixd(m_projectionMatrixOpenGL.ptr());

//        glMatrixMode(GL_MODELVIEW);
//        glPushMatrix();
//        glLoadIdentity();
////        if(d_depth.getValue()<0){
////                glRotated(180,0,0,1);
////                glRotated(180,0,1,0);

//        glMultMatrixd(m_modelViewMatrixOpenGL.ptr());

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
        glMultMatrixd(m_projmatrix.ptr());
//        gluPerspective(45.0, width / height, 0.1, 1000.0);


//        Mat4x4d mvm;
//        glGetDoublev(GL_PROJECTION,mvm.ptr());
//        std::cout << "PROJECTION = " <<  m_projmatrix << std::endl;


        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();               // Reset The Model View Matrix
        glMultMatrixd(m_viewmatrix.ptr());
    }

    double * getModelViewMatrix() { return m_viewmatrix.ptr(); }

    double * getProjectionMatrix() { return m_projmatrix.ptr(); }

private:
    Mat3x3d cvK;
    Vector3 Pcam;
    Mat3x3d Rcam;

    Mat4x4 m_viewmatrix;
    Mat4x4 m_projmatrix;
};

}
