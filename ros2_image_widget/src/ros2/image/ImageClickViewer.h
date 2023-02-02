#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/type/Vec.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/image/ImageData.h>
#include <imgui.h>
#include <imgui_impl_glfw.h>
#include <imgui_internal.h>
#include <GLFW/glfw3.h>
#include <ros2/flow/visual/MenuBar.h>
#include <ros2/flow/visual/ImGuiWindow.h>


namespace ros2::image {



class ImageClickViewer : public flow::TaskNode {
public:

	class ImageClickViewerContainer : public flow::visual::GuiInternalData
	{
	public:
		ImageClickViewerContainer()  {}
		~ImageClickViewerContainer() = default;

		void open(ImageClickViewer* key)
		{
			std::set<ImageClickViewer*>::iterator it = m_ICV.find(key);
			if(it != m_ICV.end())
				(*it)->open();
		}

		void add(ImageClickViewer* key)
		{
			m_ICV.insert(key);
		}

		void remove(ImageClickViewer* key)
		{
			m_ICV.erase(key);
		}

		virtual void draw(flow::Context *ctx) override
		{
			for(auto ICV : m_ICV)
			{
				ICV->draw(ctx);
			}
		}



	private:
		std::set<ImageClickViewer*>  m_ICV;
	};

    flow::DataLinkIn<BaseImageData> d_imageIn;
	flow::DataLinkOut<std::vector<Vec2u> > d_clickedPoints;


	ImageClickViewer()
    : d_imageIn(initLink(&d_imageIn,"image", "Image loaded"))
    , d_clickedPoints(initLink(&d_clickedPoints, "clickedPoints","Resolution"))
	, m_open(false)
	, m_init(false)
    {
        d_imageIn.addOption(flow::LinkOption::REQUIRED);
//		d_clickedPoints.addOption(flow::LinkOption::REQUIRED);
		glGenTextures(1, &m_image_texture);
	}

	~ImageClickViewer()
	{
		auto ICVContainer = flow::Context::getRootContext()->internalData().get_or_create<ImageClickViewerContainer>();
		flow::Context::getRootContext()->internalData().get_or_create<ros2::flow::visual::CustomPluginMethodsContainer>()->delCustomMethod(flow::TaskNode::getName());

		ICVContainer->remove(this);
	}


	virtual void init() override
	{
		if(m_init) return;
		m_init = true;

		auto ICVContainer = flow::Context::getRootContext()->internalData().get_or_create<ImageClickViewerContainer>();
		ICVContainer->add(this);

		ros2::flow::visual::CustomPluginMethods func = [=](flow::Context* ctx ) -> void
		{
			auto ID  = ctx->internalData().get<ImageClickViewerContainer>();
			ID->open(this);
		};

		flow::Context::getRootContext()->internalData().get_or_create<ros2::flow::visual::CustomPluginMethodsContainer>()->addCustomMethod(flow::TaskNode::getName(),func);

	}

    virtual void execute() override
    {
		init();
	}

	void open() { m_open = true; }

	void draw(flow::Context *ctx)
	{
		if(m_open)
		{
			ImGui::Begin(TaskNode::getName().c_str(), &m_open);

			if(ImGui::Button("ResetPoints"))
			{

			}
			ImGui::SameLine();

			if(ImGui::Button("FlushPoints"))
			{

			}
			ImGui::SameLine();

			ImGui::Checkbox("Delete point", &m_deletePoint);
			ImGui::BeginChild("Image",ImVec2(0, 0), false, ImGuiWindowFlags_NoMove /* Don't move when mouse is dragged over the image, to allow camera motion */);
			ImVec2 wsize = ImGui::GetWindowSize();


			if(!d_imageIn.isConnected()) return;
			if (d_imageIn->getValue().data() == NULL)
				return;

			GLenum imageType;
			GLenum imageType8;
			if(d_imageIn->getValue().channels() == 1)
			{
				imageType = GL_LUMINANCE;
				imageType8 = GL_LUMINANCE8;
			}
			else if (d_imageIn->getValue().channels() == 3)
			{
				imageType = GL_RGB;
				imageType8 = GL_RGB8;
			}
			else if (d_imageIn->getValue().channels() == 4)
			{
				imageType = GL_RGBA;
				imageType8 = GL_RGBA8;
			}
			else
			{
				std::cout<<"\033[1;31m Number of channels not supported !\033[0m\n"<<std::endl;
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
			glPixelStorei(GL_UNPACK_ROW_LENGTH, (GLint) d_imageIn->getValue().width());
        	glPixelStorei(GL_UNPACK_IMAGE_HEIGHT, (GLint) d_imageIn->getValue().height());
#endif
			glPixelStorei(GL_UNPACK_ALIGNMENT, 1),

			glTexImage2D(GL_TEXTURE_2D, 0, imageType8, d_imageIn->getValue().width(), d_imageIn->getValue().height(), 0, imageType, GL_UNSIGNED_BYTE, d_imageIn->getValue().data());



			ImVec2 imageTopLeft = ImGui::GetCursorScreenPos();
			ImVec2 imageRenderedSize = wsize;
			imageRenderedSize.y = wsize.x * d_imageIn->getValue().height()/ d_imageIn->getValue().width();

			float xScale = imageRenderedSize.x / d_imageIn->getValue().width();
			float yScale = imageRenderedSize.y / d_imageIn->getValue().height();



			ImGui::Image((void*)(intptr_t)m_image_texture,  imageRenderedSize);//, ImVec2(0, 1), ImVec2(1, 0));


			ImGui::SetItemUsingMouseWheel();

			if(ImGui::IsItemHovered()) //Mouse is on the image
			{
				if (ImGui::IsMouseClicked(ImGuiMouseButton_Left))
				{
					ImVec2 imagePixel = ImGui::GetMousePos() - imageTopLeft;
					imagePixel.x /= xScale;
					imagePixel.y /= yScale;
					imagePixel.x = (int) imagePixel.x;
					imagePixel.y = (int) imagePixel.y;
				}
			}
			glBindTexture(GL_TEXTURE_2D, 0);

			ImGui::EndChild();
			ImGui::End();
		}
	}


private:
	bool m_open;
	bool m_init;
	bool m_deletePoint;
	GLuint m_image_texture;

};

}
