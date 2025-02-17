#pragma once

#include <stdio.h>
#include <string>
#include <assist/core/model/nodes/TaskNode.h>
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

    SignalIn<TaskEvent_Any> d_scheduler;

//    DataLinkIn<ProjectionMatrixData> d_projection;
    Params<Vec2u> d_resolution;

    Params<unsigned> d_cameraId;
    Params<double> d_zNear, d_zFar;
    DataOut<BufferImageData> d_image;
    Params<bool> d_flip;



    /*!
    * \fn OpenCVOpenGlStreamer()
    * \brief Class default constructor
    */
    OpenGlStreamer()
    : d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
//    , d_projection(initLink(&d_projection, "projectionMatrix", "Model view matrix from whuch the rendering will be performed"))
//    , d_positionCamera(initParams(&d_positionCamera, "positionCamera", "Activate the positioning of the camera"))
    , d_resolution(TaskNode::initParams(&d_resolution,Vec2u(800,600),"resolution", "Resolution of the image"))
    , d_cameraId(initParams(&d_cameraId, (unsigned) 0, "cameraId", "cameraId"))
    , d_zNear(initParams(&d_zNear,1.00, "zNear", "zNear in opengl rendering"))
    , d_zFar(initParams(&d_zFar,1000.00, "zFar", "zFar in opengl rendering"))
    , d_image(initDataOut(&d_image,"image", "OutputImage"))
    , d_flip(initDataOut(&d_flip,false,"flip", "Flip Image"))
    , m_display_flag(this)
    {
        m_initialized = false;

        m_framebuffer = 0;
        m_texture = 0;
        m_depthrenderbuffer = 0;

//        installTask("updateOpenGLMatrices", std::bind(&OpenGlStreamer::updateOpenGLMatrices,this,std::placeholders::_1))
//        .addRequirements(core::TaskRequirement_Connected::create({&d_projection}))
//        .addInputs(core::TaskInput_OnModification::create({&d_resolution,&d_projection,&d_zNear,&d_zFar}))
//        .addInputs(core::TaskInput_OnTaskValidation::create());

        installTask("OpenglStreamer",[this](core::TaskEvent *){ update(); })
//        .addRequirements(core::TaskRequirement_Connected::create({&d_projection}))
        .addInputs((core::TaskInput_OnSignal::create({&d_scheduler})));
//        initOpenglContext();
//        assist::core::helper::Scheduler::addScheduler(this,"OpenglStreamer",std::bind(&OpenGlStreamer::update,this));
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

//    void updateOpenGLMatrices(core::TaskEvent *) {
//        decompose(d_projection.getValue());
//    }

//    void decompose(const image::ProjectionMatrixData & m) {
//        m.decompose(Pcam,Rcam,cvK);
//        rebuild_projection_opengl(800,600);
//        rebuild_modelview_opengl();
//    }

    void initOpenglContext() {
        // Create and bind the framebuffer

        if (m_framebuffer) glDeleteFramebuffers(1, &m_framebuffer);
        if (m_texture) glDeleteTextures(1, &m_texture);
        if (m_depthrenderbuffer) glDeleteTextures(1, &m_texture);

        glGenFramebuffers(1, &m_framebuffer);
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);

        // Create the texture

        glGenTextures(1, &m_texture);
        glBindTexture(GL_TEXTURE_2D, m_texture);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
//        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);
//        glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

        // Attach the texture to the framebuffer
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB ,  d_resolution.getValue()[0], d_resolution.getValue()[1], 0, GL_RGB, GL_UNSIGNED_BYTE, NULL);
        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);


        // The depth buffer
        glGenRenderbuffers(1, &m_depthrenderbuffer);
        glBindRenderbuffer(GL_RENDERBUFFER, m_depthrenderbuffer);
        glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, d_resolution.getValue()[0], d_resolution.getValue()[1]);
        glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, m_depthrenderbuffer);

        // Set "renderedTexture" as our colour attachement #0
        glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, m_texture, 0);
//        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, m_texture, 0);

//        glFramebufferTexture(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, m_texture, 0);
        // Set the list of draw buffers.
        GLenum DrawBuffers[1] = {GL_COLOR_ATTACHMENT0};
        glDrawBuffers(1, DrawBuffers); // "1" is the size of DrawBuffers

        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE) {
            std::cerr << "Error: Framebuffer is not complete" << std::endl;
            return ;
        }

        m_initialized = true;

        glBindFramebuffer(GL_FRAMEBUFFER,0);
//        m_camera = std::shared_ptr<gl::BaseCamera>(new utils::ProjectionMatrixCamera::InternalProjectionMatrixCamera());
    }

//    void rebuild_projection_opengl(unsigned w,unsigned h) {
//        image::ProjectionMatrixData::build_opengl_projection_matrix(cvK,
//                                                             getProjectionMatrix(),
//                                                             w,h,
//                                                             d_zNear.getValue(),
//                                                             d_zFar.getValue());
//    }

//    void rebuild_modelview_opengl() {
//        image::ProjectionMatrixData::build_opengl_modelview_matrix(Pcam,Rcam,
//                                                            getModelViewMatrix());
//    }

    void draw() {
        glBindFramebuffer(GL_FRAMEBUFFER, m_framebuffer);
        glBindTexture(GL_TEXTURE_2D, m_texture);

        // Set the viewport to match the texture size
        glViewport(0, 0, d_resolution.getValue()[0], d_resolution.getValue()[1]);

        // Poor filtering. Needed !
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
        glPixelStorei(GL_UNPACK_ROW_LENGTH, 0);

//        std::cout << "GL BIND FB = " << m_framebuffer << " TEX=" << m_texture << std::endl;

        // Clear the framebuffer with a specific color
        glClearColor(0.0f, 0.0f, 0.0f, 1.0f); // Green background
        glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_PROJECTION);  // Select The Projection Matrix
        glLoadIdentity();                // Reset The Projection Matrix
//        glMultMatrixd(m_projmatrix.ptr());

        glMatrixMode(GL_MODELVIEW);  // Select The Model View Matrix
        glLoadIdentity();               // Reset The Model View Matrix
//        glMultMatrixd(m_viewmatrix.ptr());

        auto ctx = gl::GLContext::getGlContext();
        if (d_cameraId.getValue()<ctx->getAvailCamera().size()) {
            auto it = ctx->getAvailCamera().cbegin();
            for (unsigned i=0;i<d_cameraId.getValue();i++) it++;
            (*it)->renderCamera(d_resolution.getValue()[0], d_resolution.getValue()[1]);
        }

//        Mat4x4d mvm;
//        glGetDoublev(GL_MODELVIEW_MATRIX, mvm.ptr());
//        std::cout << mvm << std::endl;


        //We should move the flags to a param

        gl::GLContext::getGlContext()->draw(&m_display_flag);


        glFlush();

        // Bind the default framebuffer
        glBindFramebuffer(GL_FRAMEBUFFER, 0);


        auto & image = d_image.beginEdit();
        // Read the pixels from the texture into a buffer
        image.resize(d_resolution.getValue()[0], d_resolution.getValue()[1]);
        glGetTextureImage(m_texture, 0, GL_RGB, GL_UNSIGNED_BYTE, image.buffersize(), image.data());

        if (d_flip.getValue()) {
            unsigned char * data = image.dataVector().data();

            unsigned length= d_resolution.getValue()[0]*image.channels();
            for (unsigned j=0;j<d_resolution.getValue()[1]/2;j++) {
                if (j>=d_resolution.getValue()[1]-j-1) continue;

                unsigned char * line_up = data + j*length;
                unsigned char * line_down = data + (d_resolution.getValue()[1]-j-1)*length;

                for (unsigned i=0;i<d_resolution.getValue()[0];i++) {
                    for (unsigned c=0;c<image.channels();c++) {
                        unsigned id_line = i*image.channels() + c;

                        //swap
                        char s = line_up[id_line];
                        line_up[id_line] = line_down[id_line];
                        line_down[id_line] = s;
                    }
                }
            }
        }

        d_image.endEdit();

    }

//    double * getModelViewMatrix() { return m_viewmatrix.ptr(); }

//    double * getProjectionMatrix() { return m_projmatrix.ptr(); }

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
    Mat3x3d cvK;
    Vector3 Pcam;
    Mat3x3d Rcam;

    GLuint m_framebuffer;
    GLuint m_texture;
    GLuint m_depthrenderbuffer;

    bool m_initialized;

    gl::DisplayFlag m_display_flag;

//    Mat4x4 m_viewmatrix;
//    Mat4x4 m_projmatrix;
};

}
