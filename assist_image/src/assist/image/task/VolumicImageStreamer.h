#pragma once

#include "assist/core/model/tasks/TaskInputs.h"
#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::image {

/*!
* \class VolumicImageStreamer
* \brief Streams individual slices from a volumetric image input
*/
class VolumicImageStreamer
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected, core::TaskRequirement_DataValid>
    , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnSignal<TaskEvent_Any>, core::TaskInput_OnTaskValidation>
{
public:

    core::DataLinkIn<BufferImageData> d_imageIn;
    core::DataLinkOut<BufferImageData> d_imageOut;
    core::Params<Vec2u> d_id;

    VolumicImageStreamer()
        : core::TaskInput_OnSignal<TaskEvent_Any>("signal")
        , d_imageIn(_init("imageIn","Volumic image input"))
        , d_imageOut(_init("imageOut","2D image output slice"))
        , d_id(_init(Vec2u(1,1),"id","Slice id range"))
        , m_imageId(1)
    {
        addRequirementsConnected({&d_imageIn});
        addRequirementsDataValid({&d_imageIn});
        core::TaskInput_OnSignal<TaskEvent_Any>::setSignalName("scheduler");
    }

protected:

    void on_modification(core::TaskEvent_Modification*) override { streamSlice(); }
    void on_signal(TaskEvent_Any*) override { streamSlice(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { streamSlice(); }

private:

    unsigned m_imageId;

    void streamSlice() {
        auto imageIn = d_imageIn.getValue();
        if (imageIn.volumeDepth() == 0 || imageIn.data() == nullptr || imageIn.empty()) { d_imageOut.setValue(BufferImageData()); return; }

        Vec2u range = d_id.getValue();
        range[0] = std::min(range[0], imageIn.volumeDepth());
        range[1] = std::min(range[1], imageIn.volumeDepth());
        d_id.setValue(range);

        m_imageId++;
        if (m_imageId > range[1]) m_imageId = range[0];

        unsigned sliceSizeBytes = imageIn.width() * imageIn.height() * imageIn.channels() * imageIn.depth();
        const unsigned char* slicePtr = imageIn[m_imageId - 1];
        if (slicePtr == nullptr) { d_imageOut.setValue(BufferImageData()); return; }

        std::vector<unsigned char> temp(sliceSizeBytes);
        memcpy(temp.data(), slicePtr, sliceSizeBytes);

        d_imageOut.setValue(BufferImageData(imageIn.width(), imageIn.height(), imageIn.channels(), imageIn.depth(), 1, temp.data()));
    }
};

}
