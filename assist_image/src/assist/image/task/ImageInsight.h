#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::image {

class ImageInsight
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected, core::TaskRequirement_DataValid>
    , public core::TaskInput<core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
{
public:

    core::DataLinkIn<BaseImageData> d_imageIn;
    core::DataLinkOut<Vec3u> d_resolution;
    core::DataLinkOut<unsigned> d_channels;

    ImageInsight()
        : d_imageIn(_init("image","Input image data"))
        , d_resolution(_init("resolution","Resolution of the input image (width, height, depth)"))
        , d_channels(_init("channels","Number of channels in the input image"))
    {
        addRequirementsConnected({&d_imageIn,&d_resolution,&d_channels});
        addRequirementsDataValid({&d_imageIn});
    }

protected:

    void on_modification(core::TaskEvent_Modification*) override { updateInfo(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { updateInfo(); }

private:

    void updateInfo() {
        const auto & img = d_imageIn.getValue();
        d_resolution.setValue(Vec3u(img.width(), img.height(), img.depth()));
        d_channels.setValue(img.channels());
    }
};

}
