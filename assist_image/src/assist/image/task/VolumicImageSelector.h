#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/RangeData.h>
#include <assist/image/data/ImageData.h>


namespace assist::image {

/*!
* \class VTKDicomLoader
* \brief For Dicom files streaming
*/
class VolumicImageSelector : public core::TaskNode {
public:

    core::Params< core::TRange<1,int> > d_id;
    core::DataLinkIn<BufferImageData> d_imageIn;
    core::DataLinkOut<BufferImageData> d_imageOut;


    /*!
    * \fn VTKDicomLoader ()
    * \brief default constructor
    */
    VolumicImageSelector()
    : d_id(initParams(&d_id,core::TRange<1,int>(0),"id","Image id"))
    , d_imageIn (initLink(&d_imageIn,"imageIn", "Volumic image input"))
    , d_imageOut(initLink(&d_imageOut,"imageOut", "2D image output"))
    {
        d_imageIn.addOption(core::LinkOption::REQUIRED);
        d_imageOut.addOption(core::LinkOption::REQUIRED);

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
		d_id.beginEdit().setMin(1);

		d_id.beginEdit().setMax(d_imageIn->getValue().depth());
        auto imageIn = d_imageIn->getValue();
        std::vector<unsigned char > temp;

        unsigned id = std::max(std::min(d_id.getValue().getValue(),(int) d_imageIn->getValue().depth()), 1);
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
