//#pragma once
//
//#include <ros2/flow/BaseObject.h>
//#include <ros2/flow/data/DataCallback.h>
//#include <ros2/flow/helper/FileRepository.h>
//#include <ros2/flow/data/DataFileName.h>
//#include <ros2/image/ImageData.h>
//#include <ros2/image/BufferImageData.h>
//#include <ros2/flow/type/Quat.h>
//#include <ros2/flow/data/RangeData.h>
//
//
//namespace ros2::image {
//
///*!
//* \class VTKDicomLoader
//* \brief For Dicom files streaming
//*/
//class VolumicImageStreamer : public flow::BaseObject {
//public:
//
//    Data<unsigned> d_scheduler;
//    Data<flow::intRange2> d_range;
//    image::DataImage d_imageIn;
//    image::DataImage d_imageOut;
//
//    DataCallback c_imageInput;
//    DataCallback c_scheduler;
//
//
//
//    /*!
//    * \fn VTKDicomLoader ()
//    * \brief default constructor
//    */
//    VolumicImageStreamer()
//    : d_scheduler(initData(&d_scheduler,"scheduler","scheduler"))
//    , d_range(initData(&d_range,"range","scheduler"))
//    , d_imageIn("imageIn", "Volumic image input",this)
//    , d_imageOut("imageOut", "2D image output",this)
//    {
//        m_imageId = 0;
//        d_range.setOption(0);
//
//        d_imageIn.setOption(flow::DataOption::IN|flow::DataOption::NO_SAVE);
//        d_imageOut.setOption(flow::DataOption::OUT|flow::DataOption::NO_SAVE);
//
//        c_imageInput.addInput(&d_imageIn);
//        c_imageInput.addCallback([=](){
//            m_imageId = 0;
//            InternalImageData::SPtr inputImage = d_imageIn.getBaseValue();
//            if(!inputImage->depth()) return;
//
//
//            d_range.beginEdit()->setMin(0);
//            d_range.beginEdit()->setMax(inputImage->depth()-1);
//
//            //Keep old parameters
//            if(d_range.getValue()[0] > d_range.getValue().max() || d_range.getValue()[0] < d_range.getValue().min())
//                d_range.beginEdit()->setVal(0,0.0);
//            if(d_range.getValue()[1] > d_range.getValue().max() || d_range.getValue()[1] < d_range.getValue().min())
//                d_range.beginEdit()->setVal(1,inputImage->depth()-1);
//
//
//
//            BufferImageData outBuff;
//            create2DBufferFromVolume(inputImage,outBuff,m_imageId);
//
//            d_imageOut.beginEdit<BufferImageData>() = outBuff;
//            d_imageOut.endEdit();
//
//        });
//
//        c_scheduler.addInputs({&d_scheduler});
//        c_scheduler.addCallback([=](){
//
//            InternalImageData::SPtr inputImage = d_imageIn.getBaseValue();
//            if(!inputImage->depth()) return;
//            ++m_imageId;
//            if((d_range.getValue()[1]-d_range.getValue()[0]+1) <= 0 )
//                m_imageId = 0;
//            else
//                m_imageId = m_imageId % (d_range.getValue()[1]-d_range.getValue()[0]+1);
//
//
//
//            BufferImageData outBuff;
//            create2DBufferFromVolume(inputImage,outBuff,d_range.getValue()[0] + m_imageId);
//
//            d_imageOut.beginEdit<BufferImageData>() = outBuff;
//            d_imageOut.endEdit();
//
//        });
//    }
//
//    inline static void create2DBufferFromVolume(InternalImageData::SPtr in, BufferImageData & out, unsigned i )
//    {
//        out.m_width   = in->width();
//        out.m_height  = in->height();
//        out.m_channel = in->channels();
//        out.m_depth = 1;
//
//
//        unsigned nbuchar = out.m_width*out.m_height*out.m_channel;
//        out.m_data.resize(nbuchar);
//
//        memcpy(out.m_data.data(), in->data(i), nbuchar*sizeof(unsigned char));
//    }
//
//    unsigned m_imageId;
//};
//
//}
