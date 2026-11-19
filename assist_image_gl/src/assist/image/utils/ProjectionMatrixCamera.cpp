#include <assist/image/utils/ProjectionMatrixCamera.h>
#include <assist/image/utils/ProjectiveSceneCamera.h>
#include <assist/image/utils/PoseCameraGL.h>
#include <assist/core/ObjectFactory.h>
#include <assist/gl/visual/OpenglFactory.h>

namespace assist::image::utils {

class ProjectiveSceneCameraGL : public assist::gl::BaseCamera {
public:
    using INTERNAL_OBJECT = ProjectiveSceneCamera;

    explicit ProjectiveSceneCameraGL(ProjectiveSceneCamera* camera) : m_camera(camera) {}

    const char* getName() const override { return m_camera->getName(); }
    std::string getClassName() const override { return "ProjectiveSceneCamera"; }
    std::string getGlClassName() const override { return "ProjectiveSceneCameraGL"; }
    void resetCamera() override {}

    void renderCamera(unsigned, unsigned) override {
        if (!m_camera->d_resolution.isConnected()) return;
        const auto resolution = m_camera->d_resolution.getValue();
        if (!resolution[0] || !resolution[1]) return;
        Mat3x3d K, R;
        Vector3 position;
        const auto & calibration = m_camera->d_projection.isConnected()
            ? m_camera->d_projection.getValue() : m_camera->d_projectionAtLoad.getValue();
        calibration.decompose(position, R, K);
        double projection[16], modelview[16];
        image::ProjectionMatrixData::build_opengl_projection_matrix(
            K, projection, resolution[0], resolution[1],
            m_camera->d_zNear.getValue(), m_camera->d_zFar.getValue());
        image::ProjectionMatrixData::build_opengl_modelview_matrix(position, R, modelview);
        glMatrixMode(GL_PROJECTION);
        glLoadMatrixd(projection);
        glMatrixMode(GL_MODELVIEW);
        glLoadMatrixd(modelview);
    }

private:
    ProjectiveSceneCamera* m_camera;
};

int ProjectiveSceneCameraGLClass = assist::gl::OpenglFactory::RegisterGL()
    .add<ProjectiveSceneCameraGL>();

int PoseCameraGLClass = assist::gl::OpenglFactory::RegisterGL()
    .add<PoseCameraGL>();

int ProjectionMatrixCameraClass = core::ObjectFactory::RegisterObject()
.add<ProjectionMatrixCamera>(R"(* The `ProjectionMatrixCamera` component creates a camera that uses an input
     * projection matrix and viewport resolution to compute OpenGL model-view
     * and projection matrices. It supports updating matrices when inputs or
     * parameters change, maintains aspect ratio, and allows retrieving the
     * camera position and orientation for rendering purposes.)"
);

}
