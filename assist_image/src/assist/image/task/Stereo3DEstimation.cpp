#include <assist/image/task/Stereo3DEstimation.h>
#include <assist/core/ObjectFactory.h>


namespace assist::image {

int Stereo3DEstimationClass = core::RegisterObject("Stereo3DEstimation")
		.add_task<Stereo3DEstimation>();

}
