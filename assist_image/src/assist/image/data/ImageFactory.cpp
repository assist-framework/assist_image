#include <assist/image/data/ImageFactory.h>

namespace assist::image {

static FactoryImage * s_factory = NULL;

FactoryImage * FactoryImage::getFactory() {
    if (s_factory == NULL) s_factory = new FactoryImage();
    return s_factory;
}

}
