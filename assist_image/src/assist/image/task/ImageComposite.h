#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::image {

class ImageComposite
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected>
    , public core::TaskInput<core::TaskInput_OnSignal<core::RTEvent>>
{
public:

    core::DataListInput<assist::image::BufferImageData> d_list_image;
    core::Params<int> d_number_image_line;
    core::DataLinkOut<assist::image::BufferImageData> d_image_output;

    ImageComposite()
        : core::TaskInput_OnSignal<core::RTEvent>("signal")
        , d_list_image(_init("image","List of input images to assemble"))
        , d_number_image_line(_init(1,"number_image_line","Number of images per row in the mosaic"))
        , d_image_output(_init("channels","Output composite mosaic image"))
    {
        addRequirementsConnected({&d_image_output});
        core::TaskInput_OnSignal<core::RTEvent>::setSignalName("scheduler");
    }

protected:

    void fillIntoLargerVector(assist::image::BufferImageData & largeImage,const assist::image::BufferImageData & smallImage,int offsetX,int offsetY,int lineWidth) {
        for (unsigned y = 0; y < smallImage.height(); ++y)
            for (unsigned x = 0; x < smallImage.width(); ++x)
                for (unsigned c = 0; c < smallImage.channels(); ++c)
                    largeImage.dataVector()[offsetY + y * lineWidth + offsetX + x * largeImage.channels() + c] =
                        smallImage.dataVector()[y * smallImage.width() * smallImage.channels() + x * smallImage.channels() + c];
    }

    void on_signal(core::RTEvent*) override {
        if (!d_list_image.getLinked().size()) return;
        if (d_number_image_line.getValue() == 0) return;

        unsigned n_row = (d_list_image.size() + d_number_image_line.getValue() - 1) / d_number_image_line.getValue();
        unsigned n_cols = (d_list_image.size() + n_row - 1) / n_row;

        unsigned width_max = 0, height_max = 0, channel_max = 0;
        for (unsigned i = 0; i < n_cols; i++) {
            unsigned w_max = 0, h_max = 0;
            for (unsigned j = i * n_cols; j < d_list_image.size(); j++) {
                const auto & img = d_list_image.getValue(j);
                if (w_max < img.width()) w_max = img.width();
                if (h_max < img.height()) h_max = img.height();
                if (channel_max < img.channels()) channel_max = img.channels();
            }
            if (width_max < w_max) width_max = w_max;
            if (height_max < h_max) height_max = h_max;
        }

        assist::image::BufferImageData & image = d_image_output.beginEdit();
        image.resize(width_max * n_cols, height_max * n_row, channel_max, 1);

        for (unsigned j = 0; j < n_row; j++) {
            unsigned offset_y = j * width_max * n_cols * channel_max * height_max;
            for (unsigned i = 0; i < n_cols; i++) {
                unsigned offset_x = i * width_max * channel_max;
                if (j * n_row + i >= d_list_image.size()) continue;
                const auto & img = d_list_image.getValue(j * n_row + i);
                fillIntoLargerVector(image, img, offset_x, offset_y, width_max * channel_max * n_cols);
            }
        }

        d_image_output.endEdit();
    }
};

}
