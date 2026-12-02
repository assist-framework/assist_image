#pragma once

#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraFactory.h>
#include <assist/gl/GLContext.h>

namespace assist::image::utils {

class ProjectionMatrixCamera : public core::SimpleTaskNode
                             , public assist::gl::BaseCamera
                             , public core::TaskRequirement_Connected
                             , public core::TaskInput_OnModification
                             , public core::TaskInput_OnTaskValidation {
public:
    core::Params<double> d_zNear, d_zFar;
    core::Params<bool> d_keepRatio;

    core::DataLinkIn<image::ProjectionMatrixData> d_projection;
    core::DataLinkIn<Vec2u> d_resolution;

    ProjectionMatrixCamera()
        : d_zNear(_init(1.00, "drawzNear", "Near clipping plane in OpenGL rendering"))
        , d_zFar(_init(1000.00, "drawzFar", "Far clipping plane in OpenGL rendering"))
        , d_keepRatio(_init(true, "keepRatio", "Maintain image aspect ratio"))
        , d_projection(_init("projection", "Input projection matrix"))
        , d_resolution(_init("resolution", "Viewport resolution"))
    {
        addRequirementsConnected({&d_resolution, &d_projection});
        addInputModification({&d_resolution, &d_projection, &d_zNear, &d_zFar});

        auto update = [this]() { this->updateOpenGLMatrices(); };

        d_zNear.add_callback(update);
        d_zFar.add_callback(update);
    }

    ~ProjectionMatrixCamera() override {
        auto& policy = get_modification_policy();
        policy.delInput(&d_resolution);
        policy.delInput(&d_projection);
        policy.delInput(&d_zNear);
        policy.delInput(&d_zFar);
    }

    const char* getName() const override { return core::TaskNode::getName(); }

    std::string getGlClassName() const override { return "ProjectionMatrixCamera"; }

protected:
    void on_modification(core::TaskEvent_Modification *) override {
        updateOpenGLMatrices();
    }

    void on_validation(core::TaskEvent_TaskValidation *) override {
        updateOpenGLMatrices();
    }

    void updateOpenGLMatrices() {
        // Scene attributes are loaded before input links. In particular, changing
        // drawzNear/drawzFar invokes their callbacks while neither input exists.
        if (!d_projection.isConnected() || !d_resolution.isConnected()) return;
        const auto& resolution = d_resolution.getValue();
        if (resolution[0] == 0 || resolution[1] == 0) return;
        decompose(d_projection.getValue());
    }

    void rebuild_projection_opengl(unsigned w, unsigned h) {
        image::ProjectionMatrixData::build_opengl_projection_matrix(cvK,
                                                                   getProjectionMatrix(),
                                                                   w, h,
                                                                   d_zNear.getValue(),
                                                                   d_zFar.getValue());
    }

    void rebuild_modelview_opengl() {
        image::ProjectionMatrixData::build_opengl_modelview_matrix(Pcam, Rcam,
                                                                   getModelViewMatrix());
    }

    void decompose(const image::ProjectionMatrixData& m) {
        m.decompose(Pcam, Rcam, cvK);
        rebuild_modelview_opengl();
        rebuild_projection_opengl(d_resolution.getValue()[0], d_resolution.getValue()[1]);
    }

    Quat getOrientation() const {
        Quat q;
        q.fromMatrix(Rcam);
        return q;
    }

    Vector3 getPosition() const { return Pcam; }
    void resetCamera() override {}
    void window_size_changed(int, int) override {}

    void renderCamera(unsigned, unsigned) override {
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        glMultMatrixd(m_projmatrix.ptr());

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        glMultMatrixd(m_viewmatrix.ptr());
    }

    double* getModelViewMatrix() { return m_viewmatrix.ptr(); }
    double* getProjectionMatrix() { return m_projmatrix.ptr(); }

private:
    Mat3x3d cvK;
    Vector3 Pcam;
    Mat3x3d Rcam;
    Mat4x4 m_viewmatrix;
    Mat4x4 m_projmatrix;
};

} // namespace assist::image::utils
