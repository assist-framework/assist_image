#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/DataListOption.h>

namespace assist::image {

class ChangeImageResolution : public core::SimpleTaskNode
                            , public core::TaskRequirement_Connected
                            , public core::TaskInput_OnModification
                            , public core::TaskInput_OnTaskValidation {
public:

    core::DataLinkIn<assist::image::BufferImageData> d_image_in;
    core::DataLinkIn<Vec2u> d_resolution;
    core::DataLinkOut<assist::image::BufferImageData> d_image_output;

    ChangeImageResolution()
        : d_image_in(_init("image_in","Input image to be resized"))
        , d_resolution(_init("resolution","Target resolution for output image"))
        , d_image_output(_init("image_out","Resized output image"))
    {
        addRequirementsConnected({&d_image_output,&d_image_in,&d_resolution});
        addInputModification({&d_image_in,&d_resolution});
    }

    ~ChangeImageResolution() override {
        auto& policy = get_modification_policy();
        policy.delInput(&d_image_in);
        policy.delInput(&d_resolution);
    }

protected:

    unsigned char getPixelValue(const std::vector<unsigned char>& img,int width,int height,int channels,int depth,int x,int y,int channel,int byteIndex=0) {
        if (x < 0) x = 0;
        if (y < 0) y = 0;
        if (x >= width) x = width - 1;
        if (y >= height) y = height - 1;
        int pixelStart = ((y * width + x) * channels + channel) * depth;
        return img[pixelStart + byteIndex];
    }

    std::vector<unsigned char> resizeImage(const std::vector<unsigned char>& inputImg,int inWidth,int inHeight,int channels,int depth,int outWidth,int outHeight,int outChannels) {
        std::vector<unsigned char> outputImg(outWidth * outHeight * outChannels * depth);
        float x_ratio = static_cast<float>(inWidth) / outWidth;
        float y_ratio = static_cast<float>(inHeight) / outHeight;
        if (depth != 1) { if (inWidth == outWidth && inHeight == outHeight) outputImg = inputImg; return outputImg; }

        for (int i = 0; i < outHeight; ++i)
            for (int j = 0; j < outWidth; ++j) {
                float px = j * x_ratio, py = i * y_ratio;
                int x = static_cast<int>(px), y = static_cast<int>(py);
                float x_diff = px - x, y_diff = py - y;

                for (int c = 0; c < outChannels; ++c) {
                    unsigned char a = getPixelValue(inputImg,inWidth,inHeight,channels,depth,x,y,c);
                    unsigned char b = getPixelValue(inputImg,inWidth,inHeight,channels,depth,x+1,y,c);
                    unsigned char cv = getPixelValue(inputImg,inWidth,inHeight,channels,depth,x,y+1,c);
                    unsigned char d = getPixelValue(inputImg,inWidth,inHeight,channels,depth,x+1,y+1,c);

                    unsigned char pixelValue = static_cast<unsigned char>(
                        a * (1 - x_diff) * (1 - y_diff) +
                        b * x_diff * (1 - y_diff) +
                        cv * (1 - x_diff) * y_diff +
                        d * x_diff * y_diff);

                    outputImg[(i * outWidth + j) * outChannels + c] = pixelValue;
                }
            }
        return outputImg;
    }

    void on_modification(core::TaskEvent_Modification*) override { resize(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { resize(); }

private:

    void resize() {
        assist::image::BufferImageData image_in = d_image_in.getValue();
        Vec2u resolution = d_resolution.getValue();
        if (resolution[0] == 0 || resolution[1] == 0) return;
        if (image_in.dataVector().empty()) return;

        std::vector<unsigned char> image_out_vec = resizeImage(
            image_in.dataVector(),
            image_in.width(), image_in.height(),
            image_in.channels(), image_in.depth(),
            resolution[0], resolution[1],
            image_in.channels());

        assist::image::BufferImageData image_out(
            resolution[0], resolution[1],
            image_in.channels(), image_in.depth(),
            1, image_out_vec.data());

        d_image_output.beginEdit();
        d_image_output.setValue(image_out);
        d_image_output.endEdit();
    }
};

}
