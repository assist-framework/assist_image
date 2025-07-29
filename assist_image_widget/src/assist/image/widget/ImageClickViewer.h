#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/visual/imgui.h>
#include <assist/visual/Utils.h>
#include <assist/visual/window/ImguiWindow.h>
#include <assist/visual/custom_gui/BaseCustomGUI.h>
#include <list>
#include <assist/core/model/TaskPolicy.h>
#include <assist/visual/window/MainWindow.h>
#include <GL/gl.h>

namespace assist::image {

class ImageClickViewer : public core::TaskNode {
public:

	class ImageClickViewerWidget : public visual::BaseCustomGUI
	{
    public:
        Params<std::string > d_taskName;

        ImageClickViewerWidget()
        : d_taskName(initParams(&d_taskName,"taskName","task name"))
        , m_task(std::weak_ptr<ImageClickViewer>())
        {
            d_taskName.signal_modification.add_callback([this](core::TaskEvent_Modification*){findTask();});
        }

		~ImageClickViewerWidget() = default;

        void findTask()
        {
            m_task = core::Context::getRootContext()->getTask(d_taskName.getValue());
            if(!std::dynamic_pointer_cast<ImageClickViewer>(m_task.lock()))
                std::cout << "ERROR ImageClickViewerWidget : "<<"no ImageClickViewer task called "<<d_taskName.getValue()<<std::endl;
        }

        void disconnect(std::string name)
        {
            if(name == d_taskName.getValue())
                m_task = std::weak_ptr<ImageClickViewer>();
        }

        virtual void parametrize()
        {
            std::vector<std::string> ICVNames;
            auto & tasks = core::Context::getRootContext()->getTasks();
            ImageClickViewer::SPtr test;
            for (auto it=tasks.cbegin();it!=tasks.cend();it++) {
                if ((test = std::dynamic_pointer_cast<ImageClickViewer>(*it)))
                    ICVNames.push_back(test->getName());
            }

            if(ICVNames.empty())
            {
                ImGui::TextWrapped("No image click viewer available in the context.");
                return;

            }
            ImGui::TextWrapped("Please select a image click viewer.");

            unsigned selected = 0;
            if(visual::comboSelection(ICVNames,selected," "))
                d_taskName.setValue(ICVNames[selected]);
        }

        virtual void draw(assist::visual::MainWindow * /*mw*/) override
        {
            auto t = m_task.lock();
            if(t) {
                std::dynamic_pointer_cast<ImageClickViewer>(t)->draw();
            } else {
                parametrize();
            }
        }
    private:
        core::TaskNode::WPtr m_task;
	};

    core::DataLinkIn<BufferImageData> d_imageIn;
	core::DataLinkOut<std::vector<Vec2i> > d_clickedPoints;
	core::Params<unsigned > d_crossSize;


	ImageClickViewer()
    : d_imageIn(initLink(&d_imageIn,"image", "Image loaded"))
    , d_clickedPoints(initLink(&d_clickedPoints, "clickedPoints","Resolution"))
    , d_crossSize(initParams(&d_crossSize, (unsigned) 5, "crossSize","Resolution"))
	, m_open(false)
	, m_init(false)
	, m_deletePoint(false)
	, m_lastImageModifcation(0)
	, m_lastCrossSizeModification(0)
	, m_lastNumberOfPoints(0)
    {
		glGenTextures(1,&m_image_texture);
	}

	~ImageClickViewer()
	{
		//TODO
//        std::string name = d_name.getValue();
//        auto gui_ctx = core::Context::getRootContext()->internalData().get<visual::CustomGuiContext>().lock();
//        if (gui_ctx==NULL) return;

//        auto & custom_gui = gui_ctx->getCustomGui();
//        ImageClickViewerWidget* test;
//        for(visual::BaseCustomGUI * GUIItem : custom_gui)
//        {
//            if ((test = dynamic_cast<ImageClickViewerWidget*>(GUIItem)))
//                test->disconnect(d_name.getValue());
//        }
	}


    void draw()
	{

			if(ImGui::Button("ResetPoints"))
			{
				m_crossPoints.clear();
			}
			ImGui::SameLine();

			if(ImGui::Button("FlushPoints"))
			{
				if(d_clickedPoints.isConnected())
				{
                    std::vector<Vec2i> &clickedPoints = d_clickedPoints.beginEdit();
					clickedPoints.resize(m_crossPoints.size());

					unsigned i = 0;
					for (auto it = m_crossPoints.begin(); it != m_crossPoints.end(); ++it, ++i)
						clickedPoints[i] = (*it);

                    d_clickedPoints.endEdit();
				}
			}
			ImGui::SameLine();

			ImGui::Checkbox("Delete point", &m_deletePoint);
			ImGui::BeginChild("Image",ImVec2(0, 0), false, ImGuiWindowFlags_NoMove /* Don't move when mouse is dragged over the image, to allow camera motion */);
			ImVec2 wsize = ImGui::GetWindowSize();


			if(!d_imageIn.isConnected()) return;
			if (d_imageIn.getValue().data() == NULL)
				return;

            if(   (m_lastImageModifcation != d_imageIn.getLinked()->getNbModification())
                ||(m_lastCrossSizeModification != d_crossSize.getNbModification())
                ||((unsigned) m_lastNumberOfPoints != m_crossPoints.size()))
			{
                m_lastImageModifcation = d_imageIn.getLinked()->getNbModification();
                m_lastCrossSizeModification = d_crossSize.getNbModification();
				m_lastNumberOfPoints = m_crossPoints.size();


				m_currImage = d_imageIn.getValue();
				addCross(m_currImage);

				GLenum imageType;
				GLenum imageType8;
				if (m_currImage.channels() == 1)
				{
					imageType = GL_LUMINANCE;
					imageType8 = GL_LUMINANCE8;
				}
				else if (m_currImage.channels() == 3)
				{
					imageType = GL_RGB;
					imageType8 = GL_RGB8;
				}
				else if (m_currImage.channels() == 4)
				{
					imageType = GL_RGBA;
					imageType8 = GL_RGBA8;
				}
				else
				{
					std::cout << "\033[1;31m Number of channels not supported !\033[0m\n" << std::endl;
					return;
				}

				// Create a OpenGL texture identifier
				glBindTexture(GL_TEXTURE_2D, m_image_texture);

				// Setup filtering parameters for display
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
				glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
				//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE); // This is required on WebGL for non power-of-two textures
				//        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE); // Same




				// Upload pixels into texture
#if defined(GL_UNPACK_ROW_LENGTH) && !defined(__EMSCRIPTEN__)
				glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint) m_currImage.width());
				glPixelStorei(GL_UNPACK_IMAGE_HEIGHT, (GLint) m_currImage.height());
#endif
				glPixelStorei(GL_UNPACK_ALIGNMENT, 1),

				glTexImage2D(GL_TEXTURE_2D, 0, imageType8, m_currImage.width(), m_currImage.height(), 0,
							 imageType, GL_UNSIGNED_BYTE, m_currImage.data());

			}

			ImVec2 imageTopLeft = ImGui::GetCursorScreenPos();
			ImVec2 imageRenderedSize = wsize;
			imageRenderedSize.y = wsize.x * m_currImage.height()/ m_currImage.width();

			float xScale = imageRenderedSize.x / m_currImage.width();
			float yScale = imageRenderedSize.y / m_currImage.height();



            ImGui::Image((intptr_t)m_image_texture,  imageRenderedSize);//, ImVec2(0, 1), ImVec2(1, 0));


            // ImGui::SetItemUsingMouseWheel();
            ImGui::SetItemKeyOwner(ImGuiKey_MouseWheelY);

			if(ImGui::IsItemHovered()) //Mouse is on the image
			{
				if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
				{

					ImVec2 imagePixel = ImGui::GetMousePos() - imageTopLeft;
					imagePixel.x /= xScale;
					imagePixel.y /= yScale;

					if(m_deletePoint)
						removeClosest(imagePixel);
					else
						addPoint(imagePixel);

				}
			}
			glBindTexture(GL_TEXTURE_2D, 0);

			ImGui::EndChild();

	}

	void addCross(image::BufferImageData & in)
	{
		for(auto pt : m_crossPoints)
		{
			drawCross(in,pt);
		}
	}

	inline void drawCross(image::BufferImageData & in, Vec2u Point)
	{
		long lineLength = d_crossSize.getValue() ;
		long lineWidth = d_crossSize.getValue() - ((d_crossSize.getValue()+1)%2);

		//Vertical Line
		for(long l = -lineLength; l<=lineLength; ++l)
		{
			for(long r = -((lineWidth-1)/2.5); r<=((lineWidth-1)/2.5); ++r)
			{
				long yv = (long) Point[1] + r;
				long xv = (long) Point[0] + l;
				long yh = (long) Point[1] + l;
				long xh = (long) Point[0] + r;

				if((xv>=0) && (yv>=0) && (xv<in.width()) && (yv<in.height()) )
					drawPixel(in, Vec2u(xv,yv));
				if((xh>=0) && (yh>=0) && (xh<in.width()) && (yh<in.height()) )
					drawPixel(in, Vec2u(xh,yh));
			}
		}
	}

	static inline void drawPixel(image::BufferImageData& in, Vec2u Point)
	{
		unsigned x = Point[0] ;//(Point[0]>0) ? Point[0] - 1 : 0;
		unsigned y = Point[1] ;//(Point[1]>0) ? Point[1] - 1 : 0;
		unsigned pixelPose = y*in.channels()*in.width() + x*in.channels();

		for(unsigned i = 0; i<in.channels(); ++i)
		{
			if(i==0 || i==3) in.dataVector()[pixelPose + i] = 255;
			else in.dataVector()[pixelPose + i] = 0;
		}
	}

	void addPoint(ImVec2 point)
	{
		m_crossPoints.push_back(Vec2u(point.x,point.y));
	}

	void removeClosest(ImVec2 point)
	{
		if(m_crossPoints.empty())
			return;

		std::list<Vec2u>::iterator closestID = m_crossPoints.begin();
		double closestDistance = std::numeric_limits<double>::max();
		Vec2d VecPoint(point.x,point.y);

		for(auto it=m_crossPoints.begin(); it!=m_crossPoints.end();++it)
		{
			double dist = (VecPoint-(*it)).norm();
			if(dist<closestDistance)
			{
				closestID = it;
				closestDistance = dist;
			}
		}
		m_crossPoints.erase(closestID);
	}


private:
	bool m_open;
	bool m_init;
	bool m_deletePoint;
	GLuint m_image_texture;
	std::list<Vec2u> m_crossPoints;
	image::BufferImageData m_currImage;

	long m_lastImageModifcation;
	long m_lastCrossSizeModification;
	long m_lastNumberOfPoints;
};

}
