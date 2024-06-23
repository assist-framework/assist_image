#pragma once

#include <stdio.h>
#include <string>
#include <assist/core/model/TaskNode.h>
#include <assist/image/data/ProjectionTypes.h>
#include <assist/image/data/ImageData.h>
#include <GL/glew.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <assist/core/helper/Scheduler.h>
#include <assist/gl/visual/VisualFactory.h>
#include <assist/core/Context.h>
#include <assist/image/utils/ProjectionMatrixCamera.h>

namespace assist::image::streamer {

/**
 * \class OpenCVOpenGlStreamer
 * Streams openGL view to cv::Mat images
 */
class OpenGlStreamer : public core::TaskNode {
public:

    Params<bool> d_positionCamera;
    DataLinkIn<ProjectionMatrixData> d_projectionMatrix;
    Params<double> d_zNear, d_zFar;
    Params<unsigned> d_width, d_height;
    DataOut<BufferImageData> d_image;
    Params<unsigned> d_tid;

    /*!
    * \fn OpenCVOpenGlStreamer()
    * \brief Class default constructor
    */
    OpenGlStreamer()
    : d_positionCamera(initParams(&d_positionCamera, "positionCamera", "Activate the positioning of the camera"))
    , d_projectionMatrix(initLink(&d_projectionMatrix, "projectionMatrix", "Model view matrix from whuch the rendering will be performed"))
    , d_zNear(initParams(&d_zNear,1.00, "drawzNear", "zNear in opengl rendering"))
    , d_zFar(initParams(&d_zFar,1000.00, "drawzFar", "zFar in opengl rendering"))
    , d_width(initParams(&d_width,(unsigned) 800, "width", "Width of the image"))
    , d_height(initParams(&d_height,(unsigned) 600, "height", "Height of the image"))
    , d_image(initData(&d_image,"image", "OutputImage"))
    , d_tid(initParams(&d_tid,(unsigned) 1, "tid","OutputImage"))
    {
        m_initialized = false;

        m_framebuffer = 0;
        m_texture = 0;
//        initOpenglContext();
        assist::core::helper::Scheduler::addScheduler(this,"OpenglStreamer",std::bind(&OpenGlStreamer::update,this));
    }

//    void init() override {
//    }

    void update() {
        if (!m_initialized) initOpenglContext();
        draw();
    }

    virtual ~OpenGlStreamer() {
        assist::core::helper::Scheduler::removeScheduler(this);
        // Clean up
        if (m_texture) glDeleteTextures(1, &m_texture);
        if (m_framebuffer) glDeleteFramebuffers(1, &m_framebuffer);
    }


    void initOpenglContext() {
        // Create and bind the framebuffer

        if (m_framebuffer) glDeleteFramebuffers(1, &m_framebuffer);
        if (m_texture) glDeleteFramebuffers(1, &m_texture);

        glGenFramebuffers(1, &m_framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);

        // Create the texture

        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D, m_texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, d_width.getValue(), d_height.getValue(), 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        // Attach the texture to the framebuffer
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_texture, 0);

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "Error: Framebuffer is not complete" << std::endl;
            return ;
        }

        m_initialized = true;

        m_camera = std::shared_ptr<gl::BaseCamera>(new utils::ProjectionMatrixCamera::InternalProjectionMatrixCamera());
    }

    void draw() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glBindTexture(GL_TEXTURE_2D, m_texture);

        // Set the viewport to match the texture size
        glViewport(0, 0, d_width.getValue(), d_height.getValue());

        // Clear the framebuffer with a specific color
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Green background
        glClear(GL_COLOR_BUFFER_BIT);

//        doRendering();

        // Bind the default framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);

        auto & image = d_image.beginEdit();
        // Read the pixels from the texture into a buffer
        image.resize(d_width.getValue(),d_height.getValue());
        glBindTexture(GL_TEXTURE_2D, d_tid.getValue());
        glGetTexImage(GL_TEXTURE_2D, 0, GL_RGB, GL_UNSIGNED_BYTE, image.data());

        d_image.endEdit();
    }


    void doRendering() {
//        if (! m_camera) return;

//        m_camera->drawScene(getViewPort(), m_simulation_bbox);

//        drawDebug();

//        drawLights();

        const Vec2i viewPort(d_width.getValue(),d_height.getValue());

        assist::gl::BoundingBox bbox;

        m_camera->drawScene(viewPort, bbox);

        m_models.clear();

        for(auto it_task = core::Context::getRootContext()->getTasks().begin(); it_task!=core::Context::getRootContext()->getTasks().end(); ++it_task) {
            //Shouldn't we try to draw tasks as well ?
            gl::BaseVisualModel::SPtr visuModelCont = (*it_task)->internalData().get<gl::BaseVisualModel>();
            if (! visuModelCont) {
                if (std::shared_ptr<gl::BaseVisualModel> visuModel = assist::gl::VisualFactory::getFactory()->create((*it_task))) {
                    (*it_task)->internalData().set<gl::BaseVisualModel>(visuModel);
                    m_models.push_back(visuModel);
                }
            } else m_models.push_back(visuModelCont);

//            for (auto it=(*it_task)->getOutputData().cbegin();it!=(*it_task)->getOutputData().cend();it++) {
//                BaseVisualModel* visuModelCont = (*it)->internalData().get<BaseVisualModel>();
//                if(! visuModelCont) {
//                    if (BaseVisualModel* visuModel = assist::gl::VisualFactory::getFactory()->create(*it) ) {
//                        (*it)->internalData().set<BaseVisualModel>(visuModel);
//                        m_models.insert(visuModel);
//                    }
//                } else m_models.insert(visuModelCont);
//            }
        }


        for(auto it = m_models.cbegin(); it!=m_models.cend(); ++it) {
            if ((*it)->d_show.getValue())
                (*it)->preDraw(m_camera.get());
        }

        for(auto it = m_models.cbegin(); it!=m_models.cend(); ++it) {
            if ((*it)->d_show.getValue())
                (*it)->draw(m_camera.get());
        }

        for(auto it = m_models.cbegin(); it!=m_models.cend(); ++it) {
            if ((*it)->d_show.getValue())
                (*it)->drawTransparent(m_camera.get());
        }

        for(auto it = m_models.cbegin(); it!=m_models.cend(); ++it) {
            if ((*it)->d_show.getValue())
                (*it)->posDraw(m_camera.get());
        }
    }
//    /*!
//    * \fn void decodeImage(cv::Mat & img)
//    * \brief Copy image to img cv::Mat
//    * \param[out] img : output image
//    */
//    void decodeImage(cv::Mat & img) override {
//        matFromViewport();
//        m_image.copyTo(img);
//    }

//    void preDrawScene() override {
//        if (! m_dirty) return;
//        m_dirty = false;

//        GLint viewport[4];
//        glGetIntegerv( GL_VIEWPORT, viewport );

//        unsigned width = viewport[2];
//        unsigned height = viewport[3]; //*/

//        if (d_positionCamera.getValue()) {
//            defaulttype::Mat4x4d projectionMatrixOpenGL;
//            defaulttype::Mat4x4d modelViewMatrixOpenGL;

//            d_projectionMatrix.getValue().decompose(projectionMatrixOpenGL,modelViewMatrixOpenGL,
//                                                    d_resolution.getValue(),
//                                                    d_zNear.getValue(),d_zFar.getValue());

//            ///////////////////////// K3
//            glMatrixMode(GL_PROJECTION);
//            glPushMatrix();
//            glLoadIdentity();
//            glMultMatrixd(projectionMatrixOpenGL.ptr());

//            glMatrixMode(GL_MODELVIEW);
//            glPushMatrix();
//            glLoadIdentity();

//            glMultMatrixd(modelViewMatrixOpenGL.ptr());
//        }

//        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

//        //declared visual params in function
////        core::visual::VisualParams vp;
//        vp->pass() = core::visual::VisualParams::Std;
//        simulation::VisualDrawVisitor vdv( vp );
//    //    vdv.setTags(this->getTags());
//        vdv.execute ( getContext() );
//        vp->pass() = core::visual::VisualParams::Transparent;
//        simulation::VisualDrawVisitor vdvt( vp );
//    //    vdvt.setTags(this->getTags());
//        vdvt.execute ( getContext() );

//        setImage(width,height);

//        if (d_positionCamera.getValue()) {
//            glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

//            glMatrixMode(GL_PROJECTION);
//            glPopMatrix();
//            glMatrixMode(GL_MODELVIEW);
//            glPopMatrix();

//        } else {
//            defaulttype::Mat4x4d mvm;
//            glGetDoublev(GL_MODELVIEW_MATRIX, mvm.ptr());
//            ProjectionMatrixData P(mvm);
//            d_projectionMatrix.setValue(mvm);

//            defaulttype::Vec2u res(width,height);
//            d_resolution.setValue(res);
//        }
//    }

////    void postDrawScene(core::visual::VisualParams* vp) override {
////        if (d_positionCamera.getValue()) return;

////        GLint viewport[4];
////        glGetIntegerv( GL_VIEWPORT, viewport );

////        unsigned width = viewport[2];
////        unsigned height = viewport[3]; //*/

//////        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

//////        //declared visual params in function
////////        core::visual::VisualParams vp;
//////        vp->pass() = core::visual::VisualParams::Std;
//////        simulation::VisualDrawVisitor vdv( vp );
//////    //    vdv.setTags(this->getTags());
//////        vdv.execute ( getContext() );
//////        vp->pass() = core::visual::VisualParams::Transparent;
//////        simulation::VisualDrawVisitor vdvt( vp );
//////    //    vdvt.setTags(this->getTags());
//////        vdvt.execute ( getContext() );

////        setImage(width,height);
////    }

//    void setImage(unsigned width,unsigned height)  {
//        // Initialise a Mat to contain the image
//        cv::Mat img = cv::Mat::zeros(height, width, CV_8UC3);

//        //use fast 4-byte alignment (default anyway) if possible
//        glPixelStorei(GL_PACK_ALIGNMENT, (img.step & 3) ? 1 : 4);

//        //set length of one complete row in destination data (doesn't need to equal img.cols)
//        glPixelStorei(GL_PACK_ROW_LENGTH, img.step/img.elemSize());

//        // Read Image from buffer
//        glReadPixels(0,0, img.cols, img.rows, GL_RGB, GL_UNSIGNED_BYTE,img.data);

//        ImageData & imgd = *d_image.beginEdit();

//        // Process buffer so it matches correct format and orientation
//        cv::Mat tempImage;
//        cv::cvtColor(img, tempImage, cv::COLOR_BGR2RGBA);
//        cv::flip(tempImage, imgd.getImage(), 0);

////        if (d_resolution.getValue()[0] != width ||
////            d_resolution.getValue()[1] != height)
////            d_resolution.setValue(defaulttype::Vec2u(imgd.width(),imgd.height()));

//        d_image.endEdit();
//    }

private :
//    bool m_dirty;
    gl::BaseCamera::SPtr m_camera;
    std::vector<gl::BaseVisualModel::SPtr> m_models;

    GLuint m_framebuffer;
    GLuint m_texture;
    bool m_initialized;
};

}
