#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/DataListOption.h>

#include <assist/core/components/RTScheduler.h>


namespace assist::image {

class ChangeImageResolution : public core::TaskNode  {
public:

    core::DataLinkIn<assist::image::BufferImageData> d_image_in;
    core::DataLinkIn<Vec2u> d_resolution;
    core::DataLinkOut<assist::image::BufferImageData> d_image_output;

    ChangeImageResolution()
        : d_image_in(initLink(&d_image_in,"image_in", "Image input"))
        , d_resolution(initLink(&d_resolution, "resolution","Resolution"))
        , d_image_output(initLink(&d_image_output, "image_out","Image in output"))
    {
        installTask("execute", std::bind(&ChangeImageResolution::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_output,&d_image_in,&d_resolution}))
                .addInputs(core::TaskInput_OnModification::create({&d_image_in,&d_resolution}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    unsigned char getPixelValue(const std::vector<unsigned char>& img, int width, int height, int channels, int x, int y, int channel) {
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= width) x = width - 1;
        if (y >= height) y = height - 1;
        return img[(y * width + x) * channels + channel];
    }

    // Bilinear interpolation function to resize the image
    std::vector<unsigned char> resizeImage(const std::vector<unsigned char>& inputImg, int m1, int n1, int c1, int m2, int n2, int c2) {
        std::vector<unsigned char> outputImg(m2 * n2 * c2);
        float x_ratio = static_cast<float>(m1) / m2;
        float y_ratio = static_cast<float>(n1) / n2;
        float px, py;

        for (int i = 0; i < n2; i++) {
            for (int j = 0; j < m2; j++) {
                px = j * x_ratio;
                py = i * y_ratio;
                int x = static_cast<int>(px);
                int y = static_cast<int>(py);
                float x_diff = px - x;
                float y_diff = py - y;

                for (int c = 0; c < c2; ++c) {
                    unsigned char a = getPixelValue(inputImg, m1, n1, c1, x, y, c);
                    unsigned char b = getPixelValue(inputImg, m1, n1, c1, x + 1, y, c);
                    unsigned char c_val = getPixelValue(inputImg, m1, n1, c1, x, y + 1, c);
                    unsigned char d = getPixelValue(inputImg, m1, n1, c1, x + 1, y + 1, c);
                    unsigned char pixelValue = static_cast<unsigned char>(
                                a * (1 - x_diff) * (1 - y_diff) +
                                b * x_diff * (1 - y_diff) +
                                c_val * (1 - x_diff) * y_diff +
                                d * x_diff * y_diff
                                );

                    outputImg[(i * m2 + j) * c2 + c] = pixelValue;
                }
            }
        }
        return outputImg;
    }


    virtual void execute(core::TaskEvent *){
        assist::image::BufferImageData image_in = d_image_in.getValue();
        std::vector<unsigned char> image_in_vec = image_in.dataVector();
        Vec2u resolution = d_resolution.getValue();


        if(resolution[0]!=0 and resolution[1]!=0){
            if(not image_in_vec.empty()){
                std::vector<unsigned char> image_out_vec = resizeImage(image_in_vec,image_in.width(),image_in.height(),image_in.channels(),resolution[0],resolution[1],image_in.channels());
                assist::image::BufferImageData image_out(resolution[0],resolution[1],image_in.channels(),image_in.depth(),image_out_vec);

                d_image_output.beginEdit();
                d_image_output.setValue(image_out);
                d_image_output.endEdit();
            }
        }
    }

};

}
