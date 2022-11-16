//#pragma once
//
//#include <ros2/flow/BaseObject.h>
//#include <ros2/flow/data/DataCallback.h>
//#include <ros2/flow/data/DataFileName.h>
//#include <ros2/image/ImageData.h>
//
//namespace ros2::image {
//
//class ImageInsight : public flow::BaseObject {
//public:
//
//    image::DataImage d_image;
//    Data<Vec3u> d_resolution;
//    Data<int> d_channels;
//
//    DataCallback c_filename;
//
//    ImageInsight()
//    : d_image("image", "Image loaded",this)
//    , d_resolution(initData(&d_resolution, "resolution","Resolution"))
//    , d_channels(initData(&d_channels, "channels","Channels"))
//    {
//        d_image.setOption(flow::DataOption::IN|flow::DataOption::NO_SAVE);
//        d_resolution.setOption(flow::DataOption::OUT|flow::DataOption::NO_SAVE);
//
//        c_filename.addInput(&d_image);
//        c_filename.addCallback([=](){
//            d_resolution.setValue(Vec3u(d_image.getBaseValue()->width(),d_image.getBaseValue()->height(),d_image.getBaseValue()->depth()));
//            d_channels.setValue(d_image.getBaseValue()->channels());
//        });
//    }
//
//
//};
//
//}
