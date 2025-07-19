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

    // Get pixel value from the input image buffer, taking into account channels and depth (bytes per channel)
    unsigned char getPixelValue(const std::vector<unsigned char>& img, int width, int height, int channels, int depth, int x, int y, int channel, int byteIndex = 0) {
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= width) x = width - 1;
        if (y >= height) y = height - 1;
        // Calculate the starting byte offset for the pixel channel
        int pixelStart = ((y * width + x) * channels + channel) * depth;
        return img[pixelStart + byteIndex];
    }

    // Bilinear interpolation for a single byte index (assuming depth bytes per channel)
    // We'll only support depth=1 here for simplicity, otherwise you'd need to interpolate each byte separately or do float conversion
    std::vector<unsigned char> resizeImage(const std::vector<unsigned char>& inputImg,
                                           int inWidth, int inHeight,
                                           int channels, int depth,
                                           int outWidth, int outHeight,
                                           int outChannels)
    {
        // Output buffer size: width * height * channels * depth
        std::vector<unsigned char> outputImg(outWidth * outHeight * outChannels * depth);

        float x_ratio = static_cast<float>(inWidth) / outWidth;
        float y_ratio = static_cast<float>(inHeight) / outHeight;

        // For now only support depth == 1 (1 byte per channel)
        if (depth != 1) {
            // Could add a warning or fallback here
            // For simplicity, just copy input if sizes are equal, else clear output
            if (inWidth == outWidth && inHeight == outHeight) {
                outputImg = inputImg;
            }
            return outputImg;
        }

        for (int i = 0; i < outHeight; ++i) {
            for (int j = 0; j < outWidth; ++j) {
                float px = j * x_ratio;
                float py = i * y_ratio;
                int x = static_cast<int>(px);
                int y = static_cast<int>(py);
                float x_diff = px - x;
                float y_diff = py - y;

                for (int c = 0; c < outChannels; ++c) {
                    unsigned char a = getPixelValue(inputImg, inWidth, inHeight, channels, depth, x, y, c);
                    unsigned char b = getPixelValue(inputImg, inWidth, inHeight, channels, depth, x + 1, y, c);
                    unsigned char c_val = getPixelValue(inputImg, inWidth, inHeight, channels, depth, x, y + 1, c);
                    unsigned char d = getPixelValue(inputImg, inWidth, inHeight, channels, depth, x + 1, y + 1, c);

                    unsigned char pixelValue = static_cast<unsigned char>(
                        a * (1 - x_diff) * (1 - y_diff) +
                        b * x_diff * (1 - y_diff) +
                        c_val * (1 - x_diff) * y_diff +
                        d * x_diff * y_diff
                        );

                    outputImg[(i * outWidth + j) * outChannels + c] = pixelValue;
                }
            }
        }
        return outputImg;
    }

    virtual void execute(core::TaskEvent *) {
        assist::image::BufferImageData image_in = d_image_in.getValue();
        Vec2u resolution = d_resolution.getValue();

        if (resolution[0] != 0 && resolution[1] != 0) {
            if (!image_in.dataVector().empty()) {
                // We only resize one slice (volumeDepth=1)
                std::vector<unsigned char> image_out_vec = resizeImage(
                    image_in.dataVector(),
                    image_in.width(), image_in.height(),
                    image_in.channels(), image_in.depth(),
                    resolution[0], resolution[1],
                    image_in.channels()
                    );

                assist::image::BufferImageData image_out(
                    resolution[0],
                    resolution[1],
                    image_in.channels(),
                    image_in.depth(),
                    1,  // volumeDepth = 1 for 2D output
                    image_out_vec.data()
                    );

                d_image_output.beginEdit();
                d_image_output.setValue(image_out);
                d_image_output.endEdit();
            }
        }
    }

};

} // namespace assist::image
