#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskInputs.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <assist/core/type/Vec.h>
#include <assist/image/data/ImageData.h>

#include <algorithm>
#include <cstring>

namespace assist::image {

/**
 * Extract the three standard medical-image planes from a volume.
 *
 * Volume memory convention is X=width, Y=height, Z=volumeDepth.  Slice indices
 * are zero-based and stored as (sagittal X, coronal Y, axial Z).
 */
class VolumeOrthogonalSlices : public core::SimpleTaskNode,
                               public core::TaskRequirement_Connected,
                               public core::TaskRequirement_DataValid,
                               public core::TaskInput_OnModification,
                               public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<BaseImageData> d_volume;
    core::DataOut<BufferImageData> d_axial;
    core::DataOut<BufferImageData> d_coronal;
    core::DataOut<BufferImageData> d_sagittal;
    core::Params<Vec3u> p_indices;

    VolumeOrthogonalSlices()
        : d_volume(_init("volume", "Input volume (X=width, Y=height, Z=volumeDepth)"))
        , d_axial(_init("axial", "Axial XY slice at indices.z"))
        , d_coronal(_init("coronal", "Coronal XZ slice at indices.y"))
        , d_sagittal(_init("sagittal", "Sagittal YZ slice at indices.x"))
        , p_indices(_init(Vec3u(0, 0, 0), "indices", "Zero-based slice indices: X=sagittal, Y=coronal, Z=axial"))
    {
        addRequirementsConnected({&d_volume});
        addRequirementsDataValid({&d_volume});
    }

protected:
    void on_modification(core::TaskEvent_Modification*) override { extract(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { extract(); }

private:
    static size_t pixelOffset(const BaseImageData& v, unsigned x, unsigned y, unsigned z)
    {
        const size_t pixelBytes = static_cast<size_t>(v.channels()) * v.depth();
        return (((static_cast<size_t>(z) * v.height() + y) * v.width()) + x) * pixelBytes;
    }

    static void copyPixel(unsigned char* dst, const BaseImageData& v,
                          unsigned x, unsigned y, unsigned z)
    {
        const size_t pixelBytes = static_cast<size_t>(v.channels()) * v.depth();
        std::memcpy(dst, v.data() + pixelOffset(v, x, y, z), pixelBytes);
    }

    void extract()
    {
        const auto& volume = d_volume.getValue();
        if (volume.empty() || volume.width() == 0 || volume.height() == 0 || volume.volumeDepth() == 0) {
            d_axial.setValue(BufferImageData());
            d_coronal.setValue(BufferImageData());
            d_sagittal.setValue(BufferImageData());
            return;
        }

        Vec3u index = p_indices.getValue();
        index[0] = std::min(index[0], volume.width() - 1);
        index[1] = std::min(index[1], volume.height() - 1);
        index[2] = std::min(index[2], volume.volumeDepth() - 1);
        const Vec3u requested = p_indices.getValue();
        if (index[0] != requested[0] || index[1] != requested[1] || index[2] != requested[2])
            p_indices.setValue(index);

        const size_t pixelBytes = static_cast<size_t>(volume.channels()) * volume.depth();

        BufferImageData axial(volume.width(), volume.height(), volume.channels(), volume.depth(), 1);
        const size_t axialBytes = static_cast<size_t>(volume.width()) * volume.height() * pixelBytes;
        std::memcpy(axial.data(), volume.data() + static_cast<size_t>(index[2]) * axialBytes, axialBytes);

        BufferImageData coronal(volume.width(), volume.volumeDepth(), volume.channels(), volume.depth(), 1);
        for (unsigned z = 0; z < volume.volumeDepth(); ++z) {
            for (unsigned x = 0; x < volume.width(); ++x) {
                const size_t out = (static_cast<size_t>(z) * volume.width() + x) * pixelBytes;
                copyPixel(coronal.data() + out, volume, x, index[1], z);
            }
        }

        BufferImageData sagittal(volume.height(), volume.volumeDepth(), volume.channels(), volume.depth(), 1);
        for (unsigned z = 0; z < volume.volumeDepth(); ++z) {
            for (unsigned y = 0; y < volume.height(); ++y) {
                const size_t out = (static_cast<size_t>(z) * volume.height() + y) * pixelBytes;
                copyPixel(sagittal.data() + out, volume, index[0], y, z);
            }
        }

        d_axial.setValue(axial);
        d_coronal.setValue(coronal);
        d_sagittal.setValue(sagittal);
    }
};

} // namespace assist::image
