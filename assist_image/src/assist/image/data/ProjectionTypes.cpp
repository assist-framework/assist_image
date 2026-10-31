#include <assist/image/data/ProjectionTypes.h>
#include <assist/core/ObjectFactory.h>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/image/utils/ProjectiveSceneCamera.h>

namespace assist::image {

int ProjectiveSceneCameraClass = core::ObjectFactory::RegisterObject()
    .add<utils::ProjectiveSceneCamera>("Calibrated projective camera selectable in the ASSIST OpenGL viewer");


int OpenProjectionDataClass = core::ObjectFactory::RegisterData()
.add<IntrinsicMatrixData >(R"(* The `IntrinsicMatrixData` class encapsulates the intrinsic parameters of a camera,
   * including focal lengths (fx, fy), skew (s), and principal point coordinates (x0, y0),
   * along with optional distortion coefficients. It provides constructors from explicit
   * parameters or 3×3 matrices, accessor methods, streaming operators, and a method to
   * generate the corresponding 3×3 camera matrix, allowing integration with computer
   * vision and 3D reconstruction pipelines.)")
.add<CornersData >(R"(* The `CornersData` class represents the four corner points of a quadrilateral in 3D space,
   * providing constructors from origin and edge vectors or explicit corner points. It offers
   * accessors for individual corners, as well as for the X and Y edge vectors, and supports
   * streaming operators for serialization and deserialization. This class is useful for
   * geometric calculations, planar transformations, and calibration tasks in 3D space.)")
.add<ProjectionMatrixData >(R"(* The `ProjectionMatrixData` class encapsulates a 3x4 camera projection matrix, providing
   * constructors from 3x4, 4x4, intrinsic/extrinsic matrices, and stream operators for I/O.
   * It enables projecting 3D points to 2D image coordinates and back, decomposing the projection
   * matrix into intrinsic (K) and extrinsic (R, camera position) components, and generating
   * OpenGL-compatible projection and modelview matrices. This class is essential for 3D computer
   * vision, camera calibration, and graphics pipelines involving perspective transformations.)"
);


}
