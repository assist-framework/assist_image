#include <assist/image/task/Stereo3DEstimation.h>
#include <assist/core/ObjectFactory.h>


namespace assist::image {

int Stereo3DEstimationClass = core::ObjectFactory::RegisterObject()
.add<Stereo3DEstimation>(R"(* The `Stereo3DEstimation` node computes 3D points from corresponding 2D
   * points in two camera views using their projection matrices. For each
   * point pair, it iteratively refines the 3D position by projecting between
   * the two camera rays and averaging the result. The number of iterations
   * is configurable through a parameter.)"
);

}
