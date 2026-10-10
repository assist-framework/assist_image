#include <assist/image/utils/ImagePlaneCorners.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/type/Quat.h>

#include <cmath>
#include <stdexcept>

namespace assist::image::utils {

ImagePlaneCorners::ImagePlaneCorners()
    : core::TaskInput_OnModification(&p_center, &p_size, &p_orientation)
    , p_center(_init(Vec3d(0.0, 0.0, 0.0), "center", "World-space image plane center"))
    , p_size(_init(Vec2d(1.0, 1.0), "size", "Physical width and height"))
    , p_orientation(_init(Vec4d(0.0, 0.0, 0.0, 1.0), "orientation", "Quaternion xyzw"))
    , d_corners(_init("corners", "Corners in 00, 10, 11, 01 texture order"))
{}

void ImagePlaneCorners::on_modification(core::TaskEvent_Modification*) { execute(); }
void ImagePlaneCorners::on_validation(core::TaskEvent_TaskValidation*) { execute(); }

void ImagePlaneCorners::execute() {
    const auto& c = p_center.getValue();
    const auto& size = p_size.getValue();
    const auto& o = p_orientation.getValue();
    if (!std::isfinite(size[0]) || !std::isfinite(size[1]) ||
        size[0] <= 0.0 || size[1] <= 0.0)
        throw std::invalid_argument("ImagePlaneCorners: size must be positive and finite");
    const double norm2 = o[0]*o[0] + o[1]*o[1] + o[2]*o[2] + o[3]*o[3];
    if (!std::isfinite(norm2) || norm2 < 1e-16)
        throw std::invalid_argument("ImagePlaneCorners: quaternion must be nonzero and finite");

    Quatd rotation(o[0], o[1], o[2], o[3]);
    rotation.normalize();
    const auto halfX = rotation.rotate(Vec3d(size[0] * 0.5, 0.0, 0.0));
    const auto halfY = rotation.rotate(Vec3d(0.0, size[1] * 0.5, 0.0));
    d_corners.setValue(CornersData(
        c - halfX - halfY,
        c + halfX - halfY,
        c + halfX + halfY,
        c - halfX + halfY));
}

static int imagePlaneCornersRegistration = core::ObjectFactory::RegisterObject()
    .add<ImagePlaneCorners>(ImagePlaneCorners::getDescription());

} // namespace assist::image::utils
