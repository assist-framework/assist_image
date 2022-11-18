#pragma once

#include <ros2/flow/model/Base.h>
#include <ros2/flow/model/TaskNode.h>
#include <ros2/flow/components/RTScheduler.h>
#include <ros2/image/ImageData.h>


namespace ros2::image {

/*!
* \class VTKDicomLoader
* \brief For Dicom files streaming
*/
class VolumicImageStreamer : public flow::TaskNode {
public:

    flow::DataLinkIn<flow::DataRTScheduler> d_scheduler;
    flow::Params<Vec2u> d_id;
    flow::DataLinkIn<BufferImageData> d_imageIn;
    flow::DataLinkOut<BufferImageData> d_imageOut;

    /*!
    * \fn VTKDicomLoader ()
    * \brief default constructor
    */
    VolumicImageStreamer()
    : d_scheduler(initLink(&d_scheduler,"scheduler","scheduler"))
    , d_imageIn (initLink(&d_imageIn,"imageIn", "Volumic image input"))
    , d_imageOut(initLink(&d_imageOut,"imageOut", "2D image output"))
    , d_id(initParams(&d_id,Vec2u(1,1),"id","Image id"))
    {
        m_imageId =1;

        d_imageIn.addOption(flow::LinkOption::REQUIRED);
        d_imageOut.addOption(flow::LinkOption::REQUIRED);
        d_scheduler.addOption(flow::LinkOption::REQUIRED);
    }

    virtual void execute() override
    {


        auto imageIn = d_imageIn->getValue();
        Vec2u range;
        range[0] = (d_id.getValue()[0]>imageIn.depth()) ? imageIn.depth() : d_id.getValue()[0];
        range[1] = (d_id.getValue()[1]>imageIn.depth()) ? imageIn.depth() : d_id.getValue()[1];
        d_id.setValue(range);
        if(!imageIn.depth()) return;

        m_imageId++;
        if(m_imageId >d_id.getValue()[1]) m_imageId = d_id.getValue()[0];

        std::vector<unsigned char > temp;

        if(d_imageIn->getValue().depth() == 0)
        {
            d_imageOut->setValue(BufferImageData(0,0,0,0,temp));
            return;
        };

        unsigned nbuchar = imageIn.width()*imageIn.height()*imageIn.channels()*1;
        temp.resize(nbuchar);

        memcpy(temp.data(),imageIn.data(m_imageId-1), nbuchar*sizeof(unsigned char));
        d_imageOut->setValue(BufferImageData(imageIn.width(),imageIn.height(),imageIn.channels(),1,temp));
    }

    unsigned m_imageId;
};

}
