#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>


namespace assist::image {

class ImageFlip : public core::TaskNode  {
public:

    core::DataLinkIn<assist::image::BufferImageData> d_in_image;
    SignalIn<core::RTEvent> d_scheduler;
    core::DataOut<assist::image::BufferImageData> d_output;

    ImageFlip()
        : d_in_image(initLink(&d_in_image,"image", "Image loaded"))
        , d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
        , d_output(initDataOut(&d_output, "out","Number of image by line"))
    {
        installTask("flip_image", std::bind(&ImageFlip::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_in_image}))
        .addInputs(core::TaskInput_OnAnyEvent::create({&d_in_image}));
    }

    void execute(core::TaskEvent *) {
        const assist::image::BaseImageData & image = d_in_image.getValue();
        assist::image::BufferImageData & out = d_output.beginEdit();

        unsigned width = image.width();
        unsigned height = image.height();
        unsigned channels = image.channels();

        out.resize(width,height,channels);

        const unsigned char * data_in = image.data();
        unsigned char * data_out = out.dataVector().data();

        unsigned length = width*channels;
        for (unsigned j=0;j<height;j++) {
            unsigned char * line_down = data_out + j*length;
            const unsigned char * line_up = data_in + (height-j-1)*length;
            memcpy(line_down,line_up,length);
        }
        d_output.endEdit();
    }

};

}
