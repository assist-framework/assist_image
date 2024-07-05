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

    core::DataListInput<assist::image::BufferImageData> d_list_image;
    core::Params<int> d_number_image_line;
    core::DataLinkOut<assist::image::BufferImageData> d_image_output;

    //    int max_width = 0;
    //    int max_height = 0;
    //    int max_channels = 0;
    int max_depth = 0;
    int i = 0;


    ImageComposite()
        : d_list_image(initLink(&d_list_image,"image", "Image loaded"))
        , d_number_image_line(initParams(&d_number_image_line, 1, "number_image_line","Number of image by line"))
        , d_image_output(initLink(&d_image_output, "channels","Channels"))
    {
        installTask("execute", std::bind(&ImageComposite::execute,this,std::placeholders::_1))
                .addRequirements(core::TaskRequirement_Connected::create({&d_image_output}))
                .addInputs(core::TaskInput_OnModification::create({&d_list_image,&d_number_image_line}))
                .addInputs(core::TaskInput_OnTaskValidation::create());

    }

    assist::image::BufferImageData fillIntoLargerVector(assist::image::BufferImageData largeImage, assist::image::BufferImageData smallImage, int offsetX, int offsetY) {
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

        // Iterate over the small vector and copy its content to the appropriate position in the large vector
        for (int y = 0; y < smallHeight; ++y) {
            int smallRowStart = y * smallWidth * smallChannels;
            int largeRowStart = (y + offsetY) * largeWidth * largeChannels + offsetX * largeChannels;

            if (smallChannels == 1) {
                // If small image has one channel, replicate it to all channels of the large image
                for (int x = 0; x < smallWidth; ++x) {
                    unsigned char pixelValue = smallVec[smallRowStart + x];
                    for (int c = 0; c < largeChannels; ++c) {
                        largeVec[largeRowStart + x * largeChannels + c] = pixelValue;
                    }
                }
            } else {
                // Copy corresponding channel data
                for (int x = 0; x < smallWidth; ++x) {
                    int smallIndex = smallRowStart + x * smallChannels;
                    int largeIndex = largeRowStart + x * largeChannels;
                    for (int c = 0; c < smallChannels; ++c) {
                        largeVec[largeIndex + c] = smallVec[smallIndex + c];
                    }
                }
            }
        }

        assist::image::BufferImageData output(largeWidth, largeHeight, largeChannels, largeImage.depth(), largeVec);
        return output;
    }


    virtual void execute(core::TaskEvent *){
        if(d_list_image.isConnected()){
            if(d_number_image_line.getValue() !=0){

                auto start = std::chrono::high_resolution_clock::now();

                int max_width = 0;
                int max_height = 0;
                std::vector<int> height;
                int max_channels = 0;
                int taille = d_list_image.size();
                int number_of_image_by_line = d_number_image_line.getValue();
                int number_of_line = (taille + number_of_image_by_line - 1) / number_of_image_by_line;

                assist::image::BufferImageData list_image = d_list_image.getValue(taille-1);

                for(int i=0;i<number_of_line;i++){
                    int max_width_temp = 0;
                    int max_height_temp = 0;
                    for(int j=0; j<number_of_image_by_line;j++){
                        if(i * number_of_image_by_line + j < taille){
                            assist::image::BufferImageData img = d_list_image.getValue(i * number_of_image_by_line + j);
                            max_width_temp += img.width();
                            if(img.channels()>max_channels){
                                max_channels = img.channels();
                            }
                            if(img.height()>max_height_temp){
                                max_height_temp = img.height();
                            }
                        }
                    }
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
