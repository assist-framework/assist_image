#pragma once

#include <assist/core/model/TaskNode.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/image/data/ImageFactory.h>
#include <assist/core/model/TaskPolicy.h>

namespace assist::image {

template<class T>
class FreezeData : public core::TaskNode {
public:

    core::DataLinkIn<core::DataRTScheduler> d_scheduler;
    core::DataLinkIn<T> d_inputDataToFreeze;
    core::DataLinkOut<T> d_freezeData;

    FreezeData()
    : d_scheduler(initLink(&d_scheduler,"scheduler","scheduler"))
    , d_inputDataToFreeze(initLink(&d_inputDataToFreeze,"inputDataToFreeze","inputDataToFreeze"))
    , d_freezeData(initLink(&d_freezeData, "freezeData", "freezeData"))
    {
        installTask(std::bind(&FreezeData::execute,this))
        .template addRequirements<core::TaskRequirement_Connected>({&d_scheduler,&d_inputDataToFreeze})
        .template addRequirements<core::TaskRequirement_DataValid>({&d_scheduler})
        .template addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification> >({&d_scheduler})
        .template addInputs<core::TaskInput_OnTaskValidation >();
    }

    virtual void execute(){
        d_freezeData.setValue(d_inputDataToFreeze.getValue());
    }

};

}
