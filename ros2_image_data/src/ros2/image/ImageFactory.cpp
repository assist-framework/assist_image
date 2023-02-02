#include <ros2/image/ImageFactory.h>

namespace ros2::image {

static FactoryImage * s_factory = NULL;

FactoryImage * FactoryImage::getFactory() {
    if (s_factory == NULL) s_factory = new FactoryImage();
    return s_factory;
}

}
