#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/RangeData.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>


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
        installTask("execute", std::bind(&VolumicImageSelector::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_imageIn,&d_imageOut}))
        .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnModification::create({&d_imageIn}))
        .addInputs(core::TaskInput_OnTaskValidation::create())
        .addInputs(core::TaskInput_OnParamModification::create({&d_id}))
        ;

    }

    virtual void execute(core::TaskEvent *)
    {
        // volumeDepth = number of slices
        unsigned volDepth = d_imageIn.getValue().volumeDepth();

        d_id.beginEdit().setMin(1);
        d_id.beginEdit().setMax(volDepth);

        auto imageIn = d_imageIn.getValue();

        if (volDepth == 0)
        {
            d_imageOut.setValue(BufferImageData(0, 0, 0, 0, 0, NULL));
            return;
        }

        unsigned sliceSizeBytes = imageIn.width() * imageIn.height() * imageIn.channels() * imageIn.depth();
        std::vector<unsigned char> temp(sliceSizeBytes);

        // Copy the selected slice (id - 1 because id starts at 1)
        unsigned id = std::max(std::min(d_id.getValue().getValue(), (int)volDepth), 1);

        memcpy(temp.data(), imageIn[id - 1], sliceSizeBytes);

        // Construct a 2D image with depth = imageIn.depth() (bytes per channel), volumeDepth = 1
        d_imageOut.setValue(BufferImageData(
            imageIn.width(),
            imageIn.height(),
            imageIn.channels(),
            imageIn.depth(),
            1,
            temp.data()));
    }

};

}
