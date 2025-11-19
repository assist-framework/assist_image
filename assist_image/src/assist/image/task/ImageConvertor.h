#pragma once

#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/image/data/ImageFactory.h>
#include <assist/core/type/DataListOption.h>

namespace assist::image {

class ImageConvertor
    : public core::SimpleTaskNode
    , public core::TaskPolicy<core::TaskRequirement_Connected, core::TaskRequirement_DataValid,
                              core::TaskInput_OnModification, core::TaskInput_OnTaskValidation>
{
public:

    core::Params<core::ListOption<std::string>> d_type;
    core::DataLinkIn<BufferImageData> d_input;

    ImageConvertor()
        : d_type(_init(core::ListOption<std::string>(&FactoryImage::getRegisteredKeys()),"type","Select the output image type"))
        , d_input(_init("input", "Input image data to convert"))
        , m_toImageT(nullptr)
    {
        addRequirementsConnected({&d_input});
        addRequirementsDataValid({&d_input});
        addInputModification({&d_input});

        #ifdef NOINPUT
        d_type.add_callback([this]() {
            m_toImageT = nullptr;
            m_toImageT = FactoryImage::createDataToT(d_type.getValue().toString(), this);
        });
        #endif
    }

protected:

    void on_modification(core::TaskEvent_Modification*) override {
        if (m_toImageT)
            m_toImageT->update(&(d_input.getValue()));
    }

    void on_validation(core::TaskEvent_TaskValidation*) override {
        if (m_toImageT)
            m_toImageT->update(&(d_input.getValue()));
    }

private:
    DataImage::SPtr m_toImageT;
};

}
