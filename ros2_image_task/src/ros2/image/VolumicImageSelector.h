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
    , d_imageIn(initLink(&d_imageIn,"imageIn", "Volumic image input"))
    , d_imageOut(initLink(&d_imageOut,"imageOut", "2D image output"))
    {
        d_imageIn.addOption(flow::LinkOption::REQUIRED);
        d_imageOut.addOption(flow::LinkOption::REQUIRED);

        d_id.addCallback([=](){
             this->execute();
         });
    }

//        c_imageInput.addInput(&d_imageIn);
//        c_imageInput.addCallback([=](){
//            InternalImageData::SPtr inputImage = d_imageIn.getBaseValue();
//            if(!inputImage->depth()) return;
//            d_range.beginEdit()->setInterval(0,inputImage->depth()-1,1);
//            if(d_range.getValue().getValue() > d_range.getValue().max() || d_range.getValue().getValue() < d_range.getValue().min())
//                d_range.beginEdit()->setVal(0,0.0);
//            d_range.beginEdit()->setVal(0.0);
//            BufferImageData outBuff;
//            create2DBufferFromVolume(inputImage,outBuff,m_imageId);
//
//            d_imageOut.beginEdit<BufferImageData>() = outBuff;
//            d_imageOut.endEdit();
//
//        });
//
//        c_scheduler.addInput(&d_range);
//        c_scheduler.addCallback([=](){
//
//            InternalImageData::SPtr inputImage = d_imageIn.getBaseValue();
//            if(!inputImage->depth()) return;
//
//            BufferImageData outBuff;
//            create2DBufferFromVolume(inputImage,outBuff,d_range.getValue().getValue());
//
//            d_imageOut.beginEdit<BufferImageData>() = outBuff;
//            d_imageOut.endEdit();
//
//        });
//    }


    virtual void execute() override
    {
        auto imageIn = d_imageIn->getValue();
        std::vector<unsigned char > temp;

        unsigned id = std::max(std::min(d_id.getValue(),d_imageIn->getValue().depth()),(unsigned) 1);
        if(id == 0)
        {
            d_imageOut->setValue(BufferImageData(0,0,0,0,temp));
            return;
        };

        unsigned nbuchar = imageIn.width()*imageIn.height()*imageIn.channels();
        temp.resize(nbuchar);

        memcpy(temp.data(),imageIn.data(id-1), nbuchar*sizeof(unsigned char));
        d_imageOut->setValue(BufferImageData(imageIn.width(),imageIn.height(),imageIn.channels(),1,temp));

    }

};

}
