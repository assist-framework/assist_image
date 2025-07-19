#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::image {

/*!
* \class VolumicImageStreamer
* \brief Streaming slices from a volumic image input
*/
class VolumicImageStreamer : public core::TaskNode {
public:

    SignalIn<TaskEvent_Any> d_scheduler;
    core::DataLinkIn<BufferImageData> d_imageIn;
    core::DataLinkOut<BufferImageData> d_imageOut;
    core::Params<Vec2u> d_id;

    VolumicImageStreamer()
        : d_scheduler(initSignal(&d_scheduler,"scheduler","scheduler"))
        , d_imageIn(initLink(&d_imageIn,"imageIn", "Volumic image input"))
        , d_imageOut(initLink(&d_imageOut,"imageOut", "2D image output"))
        , d_id(initParams(&d_id, Vec2u(1,1), "id", "Image slice id range"))
        , m_imageId(1)
    {
        installTask("execute", std::bind(&VolumicImageStreamer::execute,this,std::placeholders::_1))
            .addRequirements(core::TaskRequirement_Connected::create({&d_imageIn}))
            .addRequirements(core::TaskRequirement_DataValid::create({&d_imageIn}))
            .addInputs(core::TaskInput_OnModification::create({&d_imageIn}))
            .addInputs(core::TaskInput_OnSignal::create({&d_scheduler}))
            .addInputs(core::TaskInput_OnTaskValidation::create());
    }

    virtual void execute(core::TaskEvent *)
    {
        auto imageIn = d_imageIn.getValue();

        // Vérifie qu'on a un volume non vide
        if (imageIn.volumeDepth() == 0 || imageIn.data() == nullptr || imageIn.empty()) {
            d_imageOut.setValue(BufferImageData()); // image vide
            return;
        }

        // Clamp id range en fonction du nombre de slices (volumeDepth)
        Vec2u range = d_id.getValue();
        range[0] = std::min(range[0], imageIn.volumeDepth());
        range[1] = std::min(range[1], imageIn.volumeDepth());
        d_id.setValue(range);

        // Incrémente la tranche courante, wrap dans l’intervalle [range[0], range[1]]
        m_imageId++;
        if (m_imageId > range[1]) {
            m_imageId = range[0];
        }

        // Calcule la taille d'une tranche en octets : largeur * hauteur * channels * bytes per channel
        unsigned sliceSizeBytes = imageIn.width() * imageIn.height() * imageIn.channels() * imageIn.depth();

        // Récupère le pointeur vers la tranche (slice)
        const unsigned char* slicePtr = imageIn[m_imageId - 1];

        // Sécurité : vérifie que slicePtr n'est pas nul
        if (slicePtr == nullptr) {
            d_imageOut.setValue(BufferImageData()); // image vide
            return;
        }

        // Copie les données de la tranche dans un buffer temporaire
        std::vector<unsigned char> temp(sliceSizeBytes);
        memcpy(temp.data(), slicePtr, sliceSizeBytes);

        // Construit l'image 2D résultat avec volumeDepth = 1 et profondeur inchangée
        d_imageOut.setValue(BufferImageData(
            imageIn.width(),
            imageIn.height(),
            imageIn.channels(),
            imageIn.depth(),
            1,
            temp.data()
            ));
    }

private:
    unsigned m_imageId;
};

} // namespace assist::image
