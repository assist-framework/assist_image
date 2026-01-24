#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/image/data/ImageData.h>

namespace assist::image {

/*!
* \class VolumicImageSelector
* \brief Selects a 2D slice from a volumetric image based on a parametric ID
*/
class VolumicImageSelector : public core::SimpleTaskNode
                           , public core::TaskRequirement_Connected
                           , public core::TaskRequirement_DataValid
                           , public core::TaskInput_OnModification
                           , public core::TaskInput_OnTaskValidation {
public:

    core::DataLinkIn<BufferImageData> d_imageIn;
    core::DataLinkOut<BufferImageData> d_imageOut;
    core::Params<core::TRange<1,int>> d_id;

    VolumicImageSelector()
        : d_imageIn(_init("imageIn","Volumic image input"))
        , d_imageOut(_init("imageOut","Selected 2D image output"))
        , d_id(_init(core::TRange<1,int>(0),"id","Slice ID to select"))
    {
        addRequirementsConnected({&d_imageIn,&d_imageOut});
        addRequirementsDataValid({&d_imageIn});
    }

protected:

    void on_modification(core::TaskEvent_Modification*) override { selectSlice(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { selectSlice(); }

private:

    void selectSlice() {
        auto imageIn = d_imageIn.getValue();
        unsigned volDepth = imageIn.volumeDepth();

        d_id.beginEdit().setMin(1);
        d_id.beginEdit().setMax(volDepth);

        if (volDepth == 0) {
            d_imageOut.setValue(BufferImageData(0,0,0,0,0,nullptr));
            return;
        }

        unsigned sliceSizeBytes = imageIn.width() * imageIn.height() * imageIn.channels() * imageIn.depth();
        std::vector<unsigned char> temp(sliceSizeBytes);

        unsigned id = std::max(std::min(d_id.getValue().getValue(), (int)volDepth), 1);
        memcpy(temp.data(), imageIn[id - 1], sliceSizeBytes);

        d_imageOut.setValue(BufferImageData(imageIn.width(), imageIn.height(), imageIn.channels(), imageIn.depth(), 1, temp.data()));
    }
};

}
