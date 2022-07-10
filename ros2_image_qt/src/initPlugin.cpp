#include <ros2/flow/helper/PluginRepository.h>
#include <iostream>

namespace ros2::cimg::qt {

static void initPlugin(void) __attribute__((constructor));
static void initPlugin(void) {
    ros2::flow::helper::PluginRepository::registerPlugin("ros2_image_qt");


}

}

