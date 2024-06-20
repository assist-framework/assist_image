#include <assist/image/utils/ProjectionMatrixComposite.h>
#include <assist/core/ObjectFactory.h>

namespace assist::image::utils {

int ProjectionMatrixCompositeClass = core::RegisterObject("ProjectionMatrixComposite")
.add_task<ProjectionMatrixComposite>();

}
