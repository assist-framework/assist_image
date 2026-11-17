#pragma once

#include <assist/image/data/ProjectionTypes.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/model/tasks/TaskRequirements.h>

namespace assist::image::utils {

class ProjectionMatrixComposite : public core::SimpleTaskNode
                                , public core::TaskRequirement_Connected
                                , public core::TaskInput_OnModification
                                , public core::TaskInput_OnTaskValidation {
public:
    core::DataLinkIn<image::IntrinsicMatrixData> d_intrinsicMatrix;
    core::DataLinkIn<image::ExtrinsicMatrixData> d_extrinsicMatrix;
    core::DataLinkOut<image::ProjectionMatrixData> d_projectionMatrix;

    ProjectionMatrixComposite()
        : d_intrinsicMatrix(_init("intrinsicMatrix", "Intrinsic matrix of the camera"))
        , d_extrinsicMatrix(_init("extrinsicMatrix", "Extrinsic matrix of the camera"))
        , d_projectionMatrix(_init("projectionMatrix", "Computed projection matrix (ModelView)"))
    {
        addRequirementsConnected({&d_projectionMatrix, &d_intrinsicMatrix, &d_extrinsicMatrix});
        addInputModification({&d_intrinsicMatrix, &d_extrinsicMatrix});
    }

    ~ProjectionMatrixComposite() override {
        auto& policy = get_modification_policy();
        policy.delInput(&d_intrinsicMatrix);
        policy.delInput(&d_extrinsicMatrix);
    }

protected:
    void on_modification(core::TaskEvent_Modification *) override { execute(); }
    void on_validation(core::TaskEvent_TaskValidation *) override { execute(); }

private:
    void execute() {
        image::ProjectionMatrixData P(d_intrinsicMatrix.getValue(), d_extrinsicMatrix.getValue());
        d_projectionMatrix.setValue(P);
    }
};

} // namespace assist::image::utils
