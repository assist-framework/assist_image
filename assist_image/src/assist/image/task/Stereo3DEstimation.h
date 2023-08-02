#pragma once
#include <assist/core/model/Base.h>
#include <assist/core/model/TaskNode.h>
#include <assist/core/type/RangeData.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/image/data/ProjectionTypes.h>

namespace assist::image
{

class Stereo3DEstimation : public core::TaskNode
{
public:
	DataLinkIn<std::vector<Vec2i>> d_pointsA;
	DataLinkIn<std::vector<Vec2i>> d_pointsB;
	DataLinkIn<ProjectionMatrixData> d_cameraAProjection;
	DataLinkIn<ProjectionMatrixData> d_cameraBProjection;

	DataLinkOut<std::vector<Vec3d>> d_3Dpoints;

	Params<unsigned> p_iterations;

	Stereo3DEstimation()
	: d_pointsA(initLink(&d_pointsA,"pointsA","pointsA"))
	, d_pointsB(initLink(&d_pointsB,"pointsB","pointsB"))
	, d_cameraAProjection(initLink(&d_cameraAProjection,"cameraAProjection","cameraAProjection"))
	, d_cameraBProjection(initLink(&d_cameraBProjection,"cameraBProjection","cameraBProjection"))
	, d_3Dpoints(initLink(&d_3Dpoints,"3Dpoints","3Dpoints"))
	, p_iterations(initParams(&p_iterations,(unsigned) 1 ,"iterations","iterations"))
	{

        m_task = installTask("execute",std::bind(&Stereo3DEstimation::doDetection,this,std::placeholders::_1))
		.addInputs<core::TaskInput_OnEvent<core::TaskEvent_Modification>>({&d_pointsA,&d_pointsB,&d_cameraAProjection,&d_cameraBProjection})
		.addInputs<core::TaskInput_OnTaskValidation>()
		.addRequirements<core::TaskRequirement_Connected>({&d_pointsA,&d_pointsB,&d_cameraAProjection,&d_cameraBProjection,&d_3Dpoints})
		.addRequirements<core::TaskRequirement_DataValid>({&d_pointsA,&d_pointsB,&d_cameraAProjection,&d_cameraBProjection});

        p_iterations.addCallback([this](){
            m_task->execute(core::TaskEvent::create<core::TaskEvent>());
        });

	}


    void doDetection(core::TaskEvent*)
	{

		if(d_pointsA.getValue().size() != d_pointsB.getValue().size())
		{
			serr << "Input points are not of the same size" << sendl;
			return;
		}

		auto & output = d_3Dpoints.beginEdit();

		auto & projectionA = d_cameraAProjection.getValue();
		auto & projectionB = d_cameraBProjection.getValue();

		auto & pointsA = d_pointsA.getValue();
		auto & pointsB = d_pointsB.getValue();

		output.clear();

		Vec3d camFrom;
		Vec3d camDest;

		Matrix3 Rfrom, Kfrom ;
		projectionA.decompose(camFrom,Rfrom,Kfrom) ;

		Matrix3 Rdest, Kdest ;
		projectionB.decompose(camDest,Rdest,Kdest) ;


		for(unsigned i=0; i<pointsA.size();i++)
		{

			auto optCenterProjectFrom = projectionA.get3DFrom2DPosition(pointsA[i][0],pointsA[i][1],1);
			auto optCenterProjectDest = projectionB.get3DFrom2DPosition(pointsB[i][0],pointsB[i][1],1);

			//Compute the first projection vector
			Vec3d vFrom=optCenterProjectFrom - camFrom;
			vFrom/=vFrom.norm();

			//Compute the second projection vector
			Vec3d vDest=optCenterProjectDest - camDest;
			vDest/=vDest.norm();

			//Initiate the points
			Vec3d pointFrom=optCenterProjectFrom;
			Vec3d projFrom = pointFrom;
			for(unsigned j=0; j<p_iterations.getValue(); j++)
			{
				//Project first point on second projective line
				projFrom  = dot(pointFrom - camDest,vDest)*vDest + camDest;

				//Reproject the projection on the first projection line
				pointFrom = dot(projFrom  - camFrom,vFrom)*vFrom + camFrom;
			}
			output.push_back((pointFrom+projFrom)/2);
		}



	}

	core::LocalTask::SPtr m_task;
};

}
