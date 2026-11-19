#pragma once

#include <assist/image/utils/PoseCamera.h>
#include <assist/gl/camera/BaseCamera.h>
#include <assist/gl/camera/CameraHiddenCategories.h>

#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>

namespace assist::image::utils {

// OpenGL side of PoseCamera: perspective from the eye at the pose centre, looking along its local +Z.
class PoseCameraGL : public assist::gl::BaseCamera, public assist::gl::CameraHiddenCategories {
public:
    using INTERNAL_OBJECT = PoseCamera;

    explicit PoseCameraGL(PoseCamera * camera) : m_camera(camera) {}

    const char * getName() const override { return m_camera->getName(); }
    std::string getClassName() const override { return "PoseCamera"; }
    std::string getGlClassName() const override { return "PoseCameraGL"; }
    void resetCamera() override {}

    std::vector<std::string> hiddenCategories() const override {   // the "hide" categories of the PoseCamera (CameraHiddenCategories)
        std::vector<std::string> out;
        std::string word;
        for (char c : m_camera->d_hide.getValue() + " ") {
            if (c == ' ' || c == ',' || c == '\t') { if (!word.empty()) out.push_back(word); word.clear(); }
            else word += c;
        }
        return out;
    }

    void renderCamera(unsigned w, unsigned h) override {
        if (!w || !h) return;
        window_size_changed(static_cast<int>(w), static_cast<int>(h));
        const auto & pose = m_camera->d_pose.getValue();
        const Vec3d eye = pose.getCenter();
        const Vec3d forward = pose.getOrientation().rotate(Vec3d(0.0, 0.0, 1.0));
        Vec3d up = pose.getOrientation().rotate(Vec3d(0.0, 1.0, 0.0));
        // world up kept (no roll of the image with the pose), unless looking along it
        Vec3d worldUp = m_camera->d_world_up.getValue();
        if (worldUp.norm() > 1e-9) {
            worldUp -= forward * forward.dot(worldUp);
            if (worldUp.norm() > 1e-3 * m_camera->d_world_up.getValue().norm()) up = worldUp;
        }
        glMatrixMode(GL_PROJECTION);
        glLoadIdentity();
        gluPerspective(m_camera->d_fovy.getValue(), static_cast<double>(w) / static_cast<double>(h),
                       m_camera->d_zNear.getValue(), m_camera->d_zFar.getValue());
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(eye[0], eye[1], eye[2],
                  eye[0] + forward[0], eye[1] + forward[1], eye[2] + forward[2],
                  up[0], up[1], up[2]);
    }

private:
    PoseCamera * m_camera;
};

}
