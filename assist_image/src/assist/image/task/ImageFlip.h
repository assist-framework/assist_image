#pragma once

#include "assist/core/model/tasks/TaskInputs.h"
#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <cstring>

namespace assist::image {

class ImageFlip
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected>
    , public core::TaskInput<core::TaskInput_OnAnySignal>
{
public:

    core::DataLinkIn<assist::image::BufferImageData> d_in_image;
    core::DataOut<assist::image::BufferImageData> d_output;

    ImageFlip()
        : core::TaskInput_OnAnySignal("signal")
        , d_in_image(_init("image","Input image to flip vertically"))
        , d_output(_init("out","Vertically flipped output image"))
    {
        addRequirementsConnected({&d_in_image});
        core::TaskInput_OnAnySignal::setAnySignalName("scheduler");
    }

protected:

    void on_any_signal() override {
        const assist::image::BaseImageData & image = d_in_image.getValue();
        if (image.empty() || image.width() == 0 || image.height() == 0) { d_output.setValue(assist::image::BufferImageData()); return; }

        assist::image::BufferImageData & out = d_output.beginEdit();
        unsigned width = image.width(), height = image.height(), channels = image.channels(), depth = image.depth();
        out.resize(width, height, channels, depth);

        const unsigned char * data_in = image.data();
        unsigned char * data_out = out.data();
        unsigned lineSizeBytes = width * channels * depth;

        for (unsigned j = 0; j < height; j++) {
            unsigned char * line_down = data_out + j * lineSizeBytes;
            const unsigned char * line_up = data_in + (height - j - 1) * lineSizeBytes;
            memcpy(line_down, line_up, lineSizeBytes);
        }

        d_output.endEdit();
    }
};

}
