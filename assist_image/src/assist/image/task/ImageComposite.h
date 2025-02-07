#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>


namespace assist::image {

class ImageComposite : public core::TaskNode  {
public:

    core::DataListInput<assist::image::BufferImageData> d_list_image;
    SignalIn<core::RTEvent> d_scheduler;
    core::Params<int> d_number_image_line;
    core::DataLinkOut<assist::image::BufferImageData> d_image_output;

    ImageComposite()
        : d_list_image(initLink(&d_list_image,"image", "Image loaded"))
        , d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
        , d_number_image_line(initParams(&d_number_image_line, 1, "number_image_line","Number of image by line"))
        , d_image_output(initLink(&d_image_output, "channels","Channels"))
    {
        installTask("execute", std::bind(&ImageComposite::execute,this,std::placeholders::_1))
        .addRequirements(core::TaskRequirement_Connected::create({&d_image_output}))
        .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}));
    }

    void fillIntoLargerVector(
        assist::image::BufferImageData & largeImage,
        const assist::image::BufferImageData & smallImage,
        int offsetX,int offsetY,int lineWidth) {

        // Iterate over the small vector row by row and copy its content to the appropriate position in the large vector
        for (unsigned y = 0; y < smallImage.height(); ++y) {
            for (unsigned x = 0; x < smallImage.width(); ++x) {
                for (unsigned c = 0; c < smallImage.channels(); ++c) {
                    largeImage.dataVector()[offsetY + y * lineWidth + offsetX + x*largeImage.channels() + c] =
                            smallImage.dataVector()[y * smallImage.width()*smallImage.channels() + x * smallImage.channels() + c];
                }
            }
        }
    }

    void execute(core::TaskEvent *) {
        if(! d_list_image.hasInput()) return;
        if(d_number_image_line.getValue()==0) return;

        unsigned n_row = (d_list_image.size() + d_number_image_line.getValue() - 1) / d_number_image_line.getValue();
        unsigned n_cols = (d_list_image.size() + n_row - 1) / n_row;

        unsigned width_max = 0;
        unsigned height_max = 0;
        unsigned channel_max = 0;
        for (unsigned i=0;i<n_cols;i++) {
            unsigned w_max = 0;
            unsigned h_max = 0;
            for (unsigned j=i*n_cols;j<d_list_image.size();j++) {
                const assist::image::BufferImageData & img = d_list_image.getValue(j);
                if (w_max<img.width()) w_max=img.width();
                if (h_max<img.height()) h_max=img.height();
                if (channel_max<img.channels()) channel_max=img.channels();
            }
            if (width_max<w_max) width_max=w_max;
            if (height_max<h_max) height_max=h_max;
        }

        assist::image::BufferImageData & image = d_image_output.beginEdit();
        image.resize(width_max*n_cols,height_max*n_row,channel_max,1);

        for (unsigned j=0;j<n_row;j++) {
            unsigned offset_y = j*width_max*n_cols*channel_max*height_max;
            for (unsigned i=0;i<n_cols;i++) {
                unsigned offset_x = i*width_max*channel_max;
                if (j*n_row+i>=d_list_image.size()) continue;
                const assist::image::BufferImageData & img = d_list_image.getValue(j*n_row+i);
                fillIntoLargerVector(image,img,offset_x,offset_y,width_max*channel_max*n_cols);
            }
        }
        d_image_output.endEdit();

    }

};

}
