#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/image/ImageData.h>


namespace ros2::image {

/*!
* \class VTKDicomLoader
* \brief For Dicom files streaming
*/
class VolumicImageSelector : public flow::TaskNode {
public:

    flow::Params<unsigned> d_id;
    flow::DataLinkIn<BufferImageData> d_imageIn;
    flow::DataLinkOut<BufferImageData> d_imageOut;


    /*!
    * \fn VTKDicomLoader ()
    * \brief default constructor
    */
    VolumicImageSelector()
    : d_id(initParams(&d_id,(unsigned) 1,"id","Image id"))
    , d_imageIn (initLink(&d_imageIn,"imageIn", "Volumic image input"))
    , d_imageOut(initLink(&d_imageOut,"imageOut", "2D image output"))
    {
        d_imageIn.addOption(flow::LinkOption::REQUIRED);
        d_imageOut.addOption(flow::LinkOption::REQUIRED);

        d_id.addCallback([=](){
			if((!d_imageIn.isSatisfied()) || (!d_imageOut.isSatisfied()))
			{
				std::cout<<"Link option not satisfied !!"<<std::endl;
				return;
			}
		 	this->execute();
         });
    }

    virtual void execute() override
    {

        auto imageIn = d_imageIn->getValue();
        std::vector<unsigned char > temp;

        unsigned id = std::max(std::min(d_id.getValue(),d_imageIn->getValue().depth()),(unsigned) 1);
        if(d_imageIn->getValue().depth() == 0)
        {
            d_imageOut->setValue(BufferImageData(0,0,0,0,temp));
            return;
        };

        unsigned nbuchar = imageIn.width()*imageIn.height()*imageIn.channels()*1;
        temp.resize(nbuchar);

        memcpy(temp.data(),imageIn.data(id-1), nbuchar*sizeof(unsigned char));
        d_imageOut->setValue(BufferImageData(imageIn.width(),imageIn.height(),imageIn.channels(),1,temp));

    }

};

}
