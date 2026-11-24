#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/core/type/RangeData.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::image {

class Stereo3DEstimation : public core::SimpleTaskNode
                         , public core::TaskRequirement_Connected
                         , public core::TaskRequirement_DataValid
                         , public core::TaskInput_OnModification
                         , public core::TaskInput_OnTaskValidation {
public:

    core::DataLinkIn<std::vector<Vec2i>> d_pointsA;
    core::DataLinkIn<std::vector<Vec2i>> d_pointsB;
    core::DataLinkIn<ProjectionMatrixData> d_cameraAProjection;
    core::DataLinkIn<ProjectionMatrixData> d_cameraBProjection;
    core::DataLinkOut<std::vector<Vec3d>> d_3Dpoints;

    core::Params<unsigned> p_iterations;

    Stereo3DEstimation()
        : d_pointsA(_init("pointsA","2D points from camera A"))
        , d_pointsB(_init("pointsB","2D points from camera B"))
        , d_cameraAProjection(_init("cameraAProjection","Projection matrix of camera A"))
        , d_cameraBProjection(_init("cameraBProjection","Projection matrix of camera B"))
        , d_3Dpoints(_init("3Dpoints","Computed 3D points from stereo correspondence"))
        , p_iterations(_init((unsigned) 1,"iterations","Number of refinement iterations"))
    {
        addRequirementsConnected({&d_pointsA,&d_pointsB,&d_cameraAProjection,&d_cameraBProjection,&d_3Dpoints});
        addRequirementsDataValid({&d_pointsA,&d_pointsB,&d_cameraAProjection,&d_cameraBProjection});
        addInputModification({&d_pointsA,&d_pointsB,&d_cameraAProjection,&d_cameraBProjection});

        // Parameters are restored before AST links are connected.  Running the
        // detector from that intermediate state dereferences the still-null
        // point/projection links.  Once the task is valid this keeps the exact
        // historical behaviour for interactive parameter changes.
        p_iterations.add_callback([this](){
            if (isTaskValid()) doDetection();
        });
    }

protected:

    void on_modification(core::TaskEvent_Modification*) override { doDetection(); }
    void on_validation(core::TaskEvent_TaskValidation*) override { doDetection(); }

private:

    void doDetection() {
        if (d_pointsA.getValue().size() != d_pointsB.getValue().size()) { serr << "Input points are not of the same size" << sendl; return; }

        auto & output = d_3Dpoints.beginEdit();
        output.clear();

        auto & projectionA = d_cameraAProjection.getValue();
        auto & projectionB = d_cameraBProjection.getValue();
        auto & pointsA = d_pointsA.getValue();
        auto & pointsB = d_pointsB.getValue();

        Vec3d camFrom, camDest;
        Matrix3 Rfrom, Kfrom; projectionA.decompose(camFrom,Rfrom,Kfrom);
        Matrix3 Rdest, Kdest; projectionB.decompose(camDest,Rdest,Kdest);

        for (unsigned i = 0; i < pointsA.size(); i++) {
            Vec3d optCenterProjectFrom = projectionA.get3DFrom2DPosition(pointsA[i][0],pointsA[i][1],1);
            Vec3d optCenterProjectDest = projectionB.get3DFrom2DPosition(pointsB[i][0],pointsB[i][1],1);

            Vec3d vFrom = optCenterProjectFrom - camFrom; vFrom /= vFrom.norm();
            Vec3d vDest = optCenterProjectDest - camDest; vDest /= vDest.norm();

            Vec3d pointFrom = optCenterProjectFrom;
            Vec3d projFrom = pointFrom;
            for (unsigned j = 0; j < p_iterations.getValue(); j++) {
                projFrom = dot(pointFrom - camDest,vDest)*vDest + camDest;
                pointFrom = dot(projFrom - camFrom,vFrom)*vFrom + camFrom;
            }
            output.push_back((pointFrom + projFrom) / 2);
        }
    }
};

}
