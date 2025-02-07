#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>


namespace assist::image {

/*!
* \class VTKDicomLoader
* \brief For Dicom files streaming
*/
class VolumicImageStreamer : public core::TaskNode {
public:

    SignalIn<TaskEvent_Any> d_scheduler;
    core::DataLinkIn<BufferImageData> d_imageIn;
    core::DataLinkOut<BufferImageData> d_imageOut;
    core::Params<Vec2u> d_id;

    /*!
    * \fn VTKDicomLoader ()
    * \brief default constructor
    */
    VolumicImageStreamer()
    : d_scheduler(initSignal(&d_scheduler,"scheduler","scheduler"))
    , d_imageIn (initLink(&d_imageIn,"imageIn", "Volumic image input"))
    , d_imageOut(initLink(&d_imageOut,"imageOut", "2D image output"))
    , d_id(initParams(&d_id,Vec2u(1,1),"id","Image id"))
    {
        m_imageId =1;

        installTask("execute", std::bind(&VolumicImageStreamer::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_imageIn}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnModification::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
        .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    virtual void execute(core::TaskEvent *)
    {
        auto imageIn = d_imageIn.getValue();
        Vec2u range;
        range[0] = (d_id.getValue()[0]>imageIn.depth()) ? imageIn.depth() : d_id.getValue()[0];
        range[1] = (d_id.getValue()[1]>imageIn.depth()) ? imageIn.depth() : d_id.getValue()[1];
        d_id.setValue(range);
        if(!imageIn.depth()) return;

        m_imageId++;
        if(m_imageId >d_id.getValue()[1]) m_imageId = d_id.getValue()[0];

        std::vector<unsigned char > temp;

        if(d_imageIn.getValue().depth() == 0)
        {
            d_imageOut.setValue(BufferImageData(0,0,0,0,temp));
            return;
        };

        unsigned nbuchar = imageIn.width()*imageIn.height()*imageIn.channels()*1;
        temp.resize(nbuchar);

        memcpy(temp.data(),imageIn[m_imageId-1], nbuchar*sizeof(unsigned char));
        d_imageOut.setValue(BufferImageData(imageIn.width(),imageIn.height(),imageIn.channels(),1,temp));
    }

    unsigned m_imageId;
};

}
