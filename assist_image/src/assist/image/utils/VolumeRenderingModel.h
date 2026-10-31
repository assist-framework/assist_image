#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/type/Vec.h>
#include <assist/image/data/ImageData.h>
#include <assist/image/data/ImageTransform.h>

namespace assist::image::utils {

class VolumeRendering : public core::AssistNode {
public:
    core::DataLinkIn<BaseImageData> d_volume;
    core::DataLinkIn<ImageTransform> d_transform;
    core::Params<Vec3d> p_origin, p_spacing, p_rotation;
    core::Params<bool> p_showVolume, p_showAxial, p_showCoronal, p_showSagittal;
    core::Params<double> p_axialPosition, p_coronalPosition, p_sagittalPosition;
    core::Params<unsigned> p_samples;
    core::Params<double> p_opacity;
    core::Params<double> p_sliceOpacity;
    core::Params<bool> p_autoNormalize;
    core::Params<double> p_windowMin, p_windowMax;

    VolumeRendering()
        : d_volume(_init("volume", "Volumetric image (X=width, Y=height, Z=volumeDepth)"))
        , d_transform(_init("transform", "Optional patient-space DICOM transform"))
        , p_origin(_init(Vec3d(0.0, 0.0, 0.0), "origin", "Additional world-space translation"))
        , p_spacing(_init(Vec3d(1.0, 1.0, 1.0), "spacing", "Voxel spacing when transform is absent"))
        , p_rotation(_init(Vec3d(0.0, 0.0, 0.0), "rotation", "Euler rotation when transform is absent"))
        , p_showVolume(_init(true, "show_volume", "Display alpha-composited volume rendering"))
        , p_showAxial(_init(false, "show_axial", "Display the axial XY cut plane"))
        , p_showCoronal(_init(false, "show_coronal", "Display the coronal XZ cut plane"))
        , p_showSagittal(_init(false, "show_sagittal", "Display the sagittal YZ cut plane"))
        , p_axialPosition(_init(0.5, "axial_position", "Normalized axial Z position in [0,1]"))
        , p_coronalPosition(_init(0.5, "coronal_position", "Normalized coronal Y position in [0,1]"))
        , p_sagittalPosition(_init(0.5, "sagittal_position", "Normalized sagittal X position in [0,1]"))
        , p_samples(_init(192u, "volume_samples", "Number of compositing planes"))
        , p_opacity(_init(0.08, "opacity", "Global opacity multiplier"))
        , p_sliceOpacity(_init(0.2, "slice_opacity", "Opacity of each optional orthogonal cut plane"))
        , p_autoNormalize(_init(true, "auto_normalize", "Normalize scalar values"))
        , p_windowMin(_init(0.0, "window_min", "Scalar display minimum"))
        , p_windowMax(_init(1.0, "window_max", "Scalar display maximum"))
    {}
};

} // namespace assist::image::utils
