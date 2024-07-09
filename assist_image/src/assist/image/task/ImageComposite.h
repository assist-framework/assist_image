#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>

#include <iostream>
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>


namespace assist::image {

class ImageComposite : public core::TaskNode  {
public:

    SignalIn<core::RTEvent> d_scheduler;
    core::DataListInput<assist::image::BufferImageData> d_list_image;
    core::Params<int> d_number_image_line;
    core::DataLinkOut<assist::image::BufferImageData> d_image_output;

    int max_depth = 0;
    int i = 0;


    ImageComposite()
        : d_list_image(initLink(&d_list_image,"image", "Image loaded"))
        , d_scheduler(initLink(&d_scheduler, "scheduler", "Scheduler"))
        , d_number_image_line(initParams(&d_number_image_line, 1, "number_image_line","Number of image by line"))
        , d_image_output(initLink(&d_image_output, "channels","Channels"))
    {
        installTask("execute", std::bind(&ImageComposite::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_output}))
                .addInputs(core::TaskInput_OnModification::create({&d_list_image,&d_number_image_line}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
        installTask("execute", std::bind(&ImageComposite::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_output}))
                .addInputs(core::TaskInput_OnAnyEvent::create({&d_scheduler}))
                .addInputs(core::TaskInput_OnTaskValidation::create());
    }

assist::image::BufferImageData fillIntoLargerVector(
    assist::image::BufferImageData largeImage,
    assist::image::BufferImageData smallImage,
    int offsetX,
    int offsetY) {

    std::vector<unsigned char> smallVec = smallImage.dataVector();
    std::vector<unsigned char> largeVec = largeImage.dataVector();
    int smallWidth = smallImage.width();
    int smallHeight = smallImage.height();
    int largeWidth = largeImage.width();
    int largeHeight = largeImage.height();
    int smallChannels = smallImage.channels();
    int largeChannels = largeImage.channels();

    // Check if the small image fits within the large image at the given position
    if (offsetX + smallWidth > largeWidth || offsetY + smallHeight > largeHeight) {
        throw std::invalid_argument("The small vector does not fit within the larger vector at the specified position.");
    }

    // Iterate over the small vector row by row and copy its content to the appropriate position in the large vector
    for (int y = 0; y < smallHeight; ++y) {
        int smallRowIndex = y * smallWidth * smallChannels;
        int largeRowIndex = ((y + offsetY) * largeWidth + offsetX) * largeChannels;

        if (smallChannels == 1) {
            // If small image has one channel, replicate it to all channels of the large image
            for (int x = 0; x < smallWidth; ++x) {
                int smallPixelIndex = smallRowIndex + x * smallChannels;
                int largePixelIndex = largeRowIndex + x * largeChannels;
                for (int c = 0; c < largeChannels; ++c) {
                    largeVec[largePixelIndex + c] = smallVec[smallPixelIndex];
                }
            }
        } else {
            // Copy entire row block for multi-channel images
            std::copy(smallVec.begin() + smallRowIndex,
                      smallVec.begin() + smallRowIndex + smallWidth * smallChannels,
                      largeVec.begin() + largeRowIndex);
        }
    }

    assist::image::BufferImageData output(largeWidth, largeHeight, largeChannels, largeImage.depth(), largeVec);
    return output;
}

    std::vector<unsigned char> convertGrayToRGB(const std::vector<unsigned char>& grayImage, int width, int height) {
        std::vector<unsigned char> rgbImage;
        rgbImage.reserve(width * height * 3);  // Reserve space for the RGB image

        for (int i = 0; i < width * height; ++i) {
            unsigned char grayValue = grayImage[i];
            rgbImage.push_back(grayValue); // Red channel
            rgbImage.push_back(grayValue); // Green channel
            rgbImage.push_back(grayValue); // Blue channel
        }

        return rgbImage;
    }

    assist::image::BufferImageData fillLineImage(
        assist::image::BufferImageData largeImage,
        std::vector<int> list_height_line,
        std::vector<int> list_lenght,
        int number_of_line,
        int numbre_of_image_by_line) {

        int width = largeImage.width();
        int height = largeImage.height();
        int start_line = 0;
        std::vector<unsigned char> img_output_vector;
        img_output_vector.reserve(width * height * largeImage.channels());

        for (int i = 0; i < number_of_line; ++i) {
            int width_image = 0;
            for (int k = 0; k < numbre_of_image_by_line; ++k) {
                assist::image::BufferImageData img = d_list_image.getValue(k + i * numbre_of_image_by_line);
                width_image += img.width();
                if (img.channels() == 3) {
                    for (int j = 0; j < list_height_line[i]; ++j) {
                        img_output_vector.insert(img_output_vector.end(), img.dataVector().begin() + 3 * j * img.width(), img.dataVector().begin() + 3 * (j + 1) * img.width());
                    }
                }
//                else{
//                    for(int j=0;j<list_height_line[i];j++){
//                        std::vector<unsigned char> line;
//                        line.reserve(list_lenght[i]);
//                        auto start = 3 * j * img.width();
//                        auto rangeEnd = 3 * (j+1) * img.width();
//                        img_output_vector.insert(line.end(), img_output_vector.begin() + start, img_output_vector.begin() + rangeEnd);
//                    }
//                }

            }
            start_line += largeImage.channels() * list_height_line[i] * list_lenght[i];
        }
        assist::image::BufferImageData output(width, height, largeImage.channels(), largeImage.depth(), img_output_vector);
        return output;
    }

    virtual void execute(core::TaskEvent *){
        if(d_list_image.hasInput()){
            if(d_number_image_line.getValue() !=0){
                auto start_total = std::chrono::high_resolution_clock::now();

                auto start = std::chrono::high_resolution_clock::now();

                int max_width = 0;
                int max_height = 0;
                std::vector<int> height;
                std::vector<int> list_lenght;
                int max_channels = 0;
                int taille = d_list_image.size();
                int number_of_image_by_line = d_number_image_line.getValue();
                int number_of_line = (taille + number_of_image_by_line - 1) / number_of_image_by_line;

                for(int i=0;i<number_of_line;i++){
                    std::vector<assist::image::BufferImageData> list_image_temp;
                    int max_width_temp = 0;
                    int max_height_temp = 0;
                    for(int j=0; j<number_of_image_by_line;j++){
                        if(i * number_of_image_by_line + j < taille){
                            assist::image::BufferImageData img = d_list_image.getValue(i * number_of_image_by_line + j);
                            list_image_temp.push_back(img);
                            max_width_temp += img.width();
                            if(img.channels()>max_channels){
                                max_channels = img.channels();
                            }
                            if(img.height()>max_height_temp){
                                max_height_temp = img.height();
                            }
                        }
                    }
                    list_lenght.push_back(max_width_temp);
                    if(max_width_temp>max_width){
                        max_width = max_width_temp;
                    }
                    height.push_back(max_height_temp);
                    max_height += max_height_temp;
                }
                auto end = std::chrono::high_resolution_clock::now();
                std::chrono::duration<double> duration = end - start;
                std::cout << "Task 1, time : " << duration.count() << " seconds" << std::endl;

                start = std::chrono::high_resolution_clock::now();

                std::vector<unsigned char> image_vec(max_width * max_height * max_channels);
                assist::image::BufferImageData image(max_width,max_height,max_channels,1,image_vec);

                end = std::chrono::high_resolution_clock::now();
                duration = end - start;
                std::cout << "Task 2.1, time : " << duration.count() << " seconds" << std::endl;

                start = std::chrono::high_resolution_clock::now();

                int hauteur = 0;
                for(int i=0;i<number_of_line;i++){
                    int lenght = 0;
                    for(int j=0; j<number_of_image_by_line;j++){
                        if(i * number_of_image_by_line + j < taille){
                            assist::image::BufferImageData img = d_list_image.getValue(i * number_of_image_by_line + j);

                            auto start1 = std::chrono::high_resolution_clock::now();

                            image = fillIntoLargerVector(image,img,lenght,hauteur);

                            auto end1 = std::chrono::high_resolution_clock::now();
                            duration = end1 - start1;
                            std::cout << "Task fill, time : " << duration.count() << " seconds" << std::endl;

                            lenght += img.width();
                        }

                    }
                    hauteur += height[i];
                }

//                image = fillLineImage(image,height,list_lenght, number_of_line,number_of_image_by_line);

                end = std::chrono::high_resolution_clock::now();
                duration = end - start;
                std::cout << "Task 2.2, time : " << duration.count() << " seconds" << std::endl;

                start = std::chrono::high_resolution_clock::now();

                d_image_output.beginEdit();
                d_image_output.setValue(image);
                d_image_output.endEdit();
                end = std::chrono::high_resolution_clock::now();
                duration = end - start;
                std::cout << "Task 2.3, time : " << duration.count() << " seconds" << std::endl;
                duration = end - start_total;
                std::cout << "Total time : " << duration.count() << " seconds" << std::endl;
            }
            else{
                assist::image::BufferImageData image;
                d_image_output.beginEdit();
                d_image_output.setValue(image);
                d_image_output.endEdit();
            }
        }
    }

};

}
