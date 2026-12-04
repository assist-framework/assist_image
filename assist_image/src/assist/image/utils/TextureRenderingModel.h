#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::image::utils {

class TextureRendering : public core::AssistNode {
public:
    core::DataLinkIn<BaseImageData> d_inputImage;
    core::DataLinkIn<image::CornersData> d_corners;
    core::Params<bool> d_bgr;
    core::Params<bool> d_flipImage;
    core::Params<bool> d_autoNormalizeScalar;
    core::Params<double> d_windowMin;
    core::Params<double> d_windowMax;
    core::Params<bool> d_transparentNoData;
    core::Params<std::string> d_category;
    core::Params<Vec4d> d_drawcolor;

    TextureRendering()
        : d_inputImage(_init("inputImage", "2D image to render"))
        , d_corners(_init("corners", "World-space image corners in (00, 10, 11, 01) texture order"))
        , d_bgr(_init(false, "bgr", "Interpret 3/4-channel byte images as BGR/BGRA"))
        , d_flipImage(_init(false, "flipImage", "Flip texture coordinates vertically"))
        , d_autoNormalizeScalar(_init(false, "auto_normalize_scalar", "Normalize scalar images for display"))
        , d_windowMin(_init(0.0, "window_min", "Scalar display minimum"))
        , d_windowMax(_init(1.0, "window_max", "Scalar display maximum"))
        , d_transparentNoData(_init(true, "transparent_no_data", "Scalar pixels with the lowest float value (no-data marker, e.g. outside the ultrasound sector) are transparent"))
        , d_category(_init(std::string{}, "category", "Default OpenGL visibility category for this image plane"))
        , d_drawcolor(_init(Vec4d(1.0, 1.0, 1.0, 1.0), "drawcolor", "Texture modulation color and opacity"))
    {}
};

}
