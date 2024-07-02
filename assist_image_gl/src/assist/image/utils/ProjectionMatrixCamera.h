#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/model/TaskEvent.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>
#include <assist/gl/GLContext.h>

namespace assist::image::utils {


class ProjectionMatrixCamera : public assist::core::TaskNode, public assist::gl::BaseCamera  {
public:

    Params<double> d_zNear, d_zFar;
    Params<Vec2u> d_resolution;
    Params<bool> d_keepRatio;
    DataLinkIn<image::ProjectionMatrixData> d_projection;

    ProjectionMatrixCamera()
    : d_zNear(TaskNode::initParams(&d_zNear,1.00, "drawzNear", "zNear in opengl rendering"))
    , d_zFar(TaskNode::initParams(&d_zFar,1000.00, "drawzFar", "zFar in opengl rendering"))
    , d_resolution(TaskNode::initParams(&d_resolution,Vec2u(800,600),"resolution", "Resolution of the image"))
    , d_keepRatio(TaskNode::initParams(&d_keepRatio,true,"keepRatio", "Resolution of the image"))
//    , m_node(core::BaseNode::WPtr())
    , d_projection(initLink(&d_projection,"projection","Link to projection matrix"))
    {
        installTask("updateOpenGLMatrices", std::bind(&ProjectionMatrixCamera::updateOpenGLMatrices,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_projection}))
        .addInputs(core::TaskInput_OnModification::create({&d_resolution,&d_projection,&d_zNear,&d_zFar}))
        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    std::string getClassName() const override { return "ProjectionCamera"; }

    const std::vector<std::shared_ptr<core::BaseParameter> > & getCameraParams() const override { return getParams(); }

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
        m.decompose(Pcam,Rcam,cvK,true);
//        rebuild_projection_opengl();
        rebuild_modelview_opengl();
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

    virtual void resetCamera() {}

    void renderCamera(unsigned width,unsigned height) override {
        if(d_keepRatio.getValue())
        {
            double camera_ratio = ((double) d_resolution.getValue()[0]) / d_resolution.getValue()[1];
            double text_ratio = width / height;

            if (text_ratio > camera_ratio)
            {
                width = height * camera_ratio;
            }
            else
            {
                height = width / camera_ratio;
            }
        }

        rebuild_projection_opengl(d_resolution.getValue()[0],d_resolution.getValue()[1]);

//        glViewport(0, 0, width,height);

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
        glMultMatrixd(m_projmatrix);

        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();               // Reset The Model View Matrix
        glMultMatrixd(m_viewmatrix);
    }

    double * getModelViewMatrix() { return m_viewmatrix; }

    double * getProjectionMatrix() { return m_projmatrix; }

private:
    Mat3x3d cvK;
    Vector3 Pcam;
    Mat3x3d Rcam;

    double m_viewmatrix[16];
    double m_projmatrix[16];
};

}
