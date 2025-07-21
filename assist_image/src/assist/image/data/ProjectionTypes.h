#pragma once

#include <vector>
#include <assist/core/model/Base.h>
#include <assist/core/type/Mat.h>
#include <assist/core/type/vector.h>
#include <assist/core/type/RigidTypes.h>
#include <Eigen/Core>
#include <Eigen/QR>
#include <Eigen/Dense>

namespace assist
{

namespace image
{

class IntrinsicMatrixData
{
public:
    IntrinsicMatrixData() : m_fx(1), m_s(0), m_x0(0), m_fy(1), m_y0(0) {}

    IntrinsicMatrixData(double fx, double s, double x0, double fy, double y0) : m_fx(fx), m_s(s), m_x0(x0), m_fy(fy),
                                                                                m_y0(y0) {}

    IntrinsicMatrixData(const Mat3x3 &M) : m_fx(M[0][0]), m_s(M[0][1]), m_x0(M[0][2]), m_fy(M[1][1]), m_y0(M[1][2]) {}

    IntrinsicMatrixData(const Mat3x3 &M, const std::vector<double> &distCoeff) : IntrinsicMatrixData(
            M) { m_distCoeff = distCoeff; }

    friend std::istream &operator>>(std::istream &in, IntrinsicMatrixData &d)
    {
        in >> d.m_fx >> d.m_s >> d.m_x0 >> d.m_fy >> d.m_y0 >> d.m_distCoeff;
        return in;
    }

    friend std::ostream &operator<<(std::ostream &out, const IntrinsicMatrixData &d)
    {
        out << d.m_fx << " " << d.m_s << " " << d.m_x0 << " " << d.m_fy << " " << d.m_y0 << " " << d.m_distCoeff;
        return out;
    }

    Mat3x3d getCameraMatrix() const
    {
        Mat3x3d K;

        K[0][0] = m_fx;
        K[0][1] = m_s;
        K[0][2] = m_x0;

        K[1][0] = 0;
        K[1][1] = m_fy;
        K[1][2] = m_y0;

        K[2][0] = 0;
        K[2][1] = 0;
        K[2][2] = 1;

        return K;
    }

    std::vector<double> getDistortionCoefficients() const { return m_distCoeff; }

    // // see https://strawlab.org/2011/11/05/augmented-reality-with-OpenGL
    // Mat4x4d toMatrix(double n, double f) const {
    //     Mat4x4d MP;

    // Isn't it transposed?

    //     MP[0][0] = m_fx;
    //     MP[1][0] = m_s;
    //     MP[2][0] = m_x0;
    //     MP[3][0] = 0;

    //     MP[0][1] = 0;
    //     MP[1][1] = m_fy;
    //     MP[2][1] = m_y0;
    //     MP[3][1] = 0;

    //     MP[0][2] = 0;
    //     MP[1][2] = 0;
    //     MP[2][2] = -(f+n)/(f-n);
    //     MP[3][2] = (-2.0*n*f)/(f-n);

    //     MP[0][3] = 0;
    //     MP[1][3] = 0;
    //     MP[2][3] = -1;
    //     MP[3][3] = 0;

    //     return MP;
    // }

    inline double getFx() const { return m_fx; }

    inline double getS() const { return m_s; }

    inline double getX0() const { return m_x0; }

    inline double getFy() const { return m_fy; }

    inline double getY0() const { return m_y0; }

    /**
     * @brief Returns true if m_fx, m_x0, m_fy, m_y0 are all non-zero, false otherwise
     *
     * @return true
     * @return false
     */
    inline bool isDefined() const { return !(getFx() == 0.0 || getX0() == 0.0 || getFy() == 0.0 || getY0() == 0.0); }

private:
    double m_fx, m_s, m_x0, m_fy, m_y0;
    std::vector<double> m_distCoeff;
};

typedef Rigid3dTypes::Coord ExtrinsicMatrixData;


class CornersData
{
public:
    CornersData() {}

    CornersData(const Vector3 & O,const  Vector3 & X,const Vector3 & Y)
    : CornersData(O,O+X,O+X+Y,O+Y) {}

    CornersData(const Vector3 & _p00,const Vector3 & _px0,const Vector3 & _pxy,const Vector3 & _p0y)
    : p00(_p00)
    , px0(_px0)
    , pxy(_pxy)
    , p0y(_p0y) {}

    friend std::istream &operator>>(std::istream &in, CornersData &d)
    {
        in >> d.p00 >> d.px0 >> d.pxy >> d.p0y;
        return in;
    }

    friend std::ostream &operator<<(std::ostream &out, const CornersData &d)
    {
        out << d.p00 << " " << d.px0 << " " << d.pxy << " " << d.p0y;
        return out;
    }

    const Vector3 &getP00() const { return p00; }

    const Vector3 &getPX0() const { return px0; }

    const Vector3 &getPXY() const { return pxy; }

    const Vector3 &getP0Y() const { return p0y; }

    const Vector3 getX() const { return px0-p00; }

    const Vector3 getY() const { return p0y-p00; }

private:
    Vector3 p00, px0, pxy, p0y;
};


class ProjectionMatrixData
{
public:
    friend std::istream &operator>>(std::istream &in, ProjectionMatrixData &d)
    {
        in >> d.m_projectionMatrix;
        return in;
    }

    friend std::ostream &operator<<(std::ostream &out, const ProjectionMatrixData &d)
    {
        out << d.m_projectionMatrix;
        return out;
    }

    ProjectionMatrixData() : m_projectionMatrix(
            Mat3x4d(Vec4d(1.0, 0.0, 0.0, 0.0), Vec4d(0.0, 1.0, 0.0, 0.0), Vec4d(0.0, 0.0, 1.0, 0.0))) {}

    ProjectionMatrixData(const Mat3x4d &M) : m_projectionMatrix(M) {}

    ProjectionMatrixData(const Mat4x4d &P) : ProjectionMatrixData(Mat3x4d(P[0], P[1], P[2])) {}

    ProjectionMatrixData(const IntrinsicMatrixData &intrinsicMatrix, const ExtrinsicMatrixData &extrinsicMatrix)
    {
        Mat3x3d K;
        K = intrinsicMatrix.getCameraMatrix();

        Quatd camera_ori = extrinsicMatrix.getOrientation();
        Vector3 camera_pos = extrinsicMatrix.getCenter();

        Quatd Orig = camera_ori;// * Quat(Vector3(0,0,1),M_PI);// *  Quat(Vector3(1,0,0),M_PI);
        Mat3x3d Rq;
        Orig.toMatrix(Rq);

        Mat3x3d C = K * Rq.transposed();
        Vector3 T = -C * camera_pos;

        Mat3x4d M;

        for (unsigned j = 0; j < 3; j++)
        {
            for (unsigned i = 0; i < 3; i++)
            {
                M[j][i] = C[j][i];
            }
            M[j][3] = T[j];
        }
        m_projectionMatrix = M;
    }

    Vector3 get3DFrom2DPosition(double x, double y, double depth) const
    {
        Mat3x3d C;
        Vector3 T;

        for (unsigned j = 0; j < 3; j++)
        {
            for (unsigned i = 0; i < 3; i++)
            {
                C[j][i] = m_projectionMatrix[j][i];
            }
            T[j] = m_projectionMatrix[j][3];
        }

        if (oneNorm(C) == 0) return Vector3();

        Mat3x3d iC;
        if (!iC.invert(C))
            std::cerr << "Error non invertible matrix in ProjectionMatrixData::get3DFrom2DPosition" << std::endl;

        Vector3 camera_pos = -iC * T;

        return iC * Vector3(x, y, 1) * depth + camera_pos;
    }

    Vector2 get2DFrom3DPosition(const Vector3 &p) const
    {
        const Mat3x4d &P = m_projectionMatrix;

        double rx = P[0][0] * p[0] + P[0][1] * p[1] + P[0][2] * p[2] + P[0][3];
        double ry = P[1][0] * p[0] + P[1][1] * p[1] + P[1][2] * p[2] + P[1][3];
        double rz = P[2][0] * p[0] + P[2][1] * p[1] + P[2][2] * p[2] + P[2][3];

        return Vector2(rx, ry) * 1.0 / rz;
    }

    const Mat3x4d &getMatrix() const { return m_projectionMatrix; }

    void decompose(double * MP, double * MM, Vec2u resolution, double zNear = 1.0, double zFar = 1000.0) const
    {
        decompose(MP, MM, resolution[0], resolution[1], zNear, zFar);
    }

    //These matrices only depends on the projection matrix.
    //It can be stored to keep width/height later
    void decompose(Vector3 & Pcam, Mat3x3d & Rcam,Mat3x3d & K) const {
        const Mat3x4d &M = m_projectionMatrix;
        if (M[0].norm() + M[1].norm() + M[2].norm() == 0.0) return;

        Eigen::Matrix3d cvK;
        Eigen::Matrix3d cvR;
        Eigen::Vector3d cvT;
        Eigen::Matrix<double, 3, 4> cvM;

        for (unsigned j = 0; j < 3; j++)
        {
            for (unsigned i = 0; i < 4; i++)
            {
                cvM(j, i) = M[j][i];
            }
        }
        /** OLD WITH OPENCV **/
        //Perform a QR decomposition of the C matrix to recover K and R
//        cv::Mat cvM = cv::Mat(3, 4, CV_32F), cvK = cv::Mat(3, 3, CV_32F), cvR = cv::Mat(3, 3, CV_32F), cvT = cv::Mat(4, 1, CV_32F);
//
//        for (unsigned j = 0; j < 3; j++) {
//            for (unsigned i = 0; i < 4; i++) {
//                cvM.at<float>(j, i) = M[j][i];
//            }
//        }
//
//        cv::decomposeProjectionMatrix(cvM, cvK, cvR, cvT);
//
//        //Extrinsic
//        Vector3 camera_pos = Vector3(cvT.at<float>(0, 0), cvT.at<float>(1, 0), cvT.at<float>(2, 0)) * 1.0 / cvT.at<float>(3, 0);



        /** NO OPENCV **/
        /** K computation **/
        //C = KR
        //C*C^t = KK^t or K is upper triangular
        //P = ones on the antidiagonal, transposition matrix inverting the order of either the column or the lines depending on the multiplication (left or right) --> P=P^t=P^-1, P*P = I
        //LL^t decomposition of PCC^tP gives L that equals L = PKP --> K = PLP
        //Result is very close to the decomposeProjectionMatrix methods, it only requires an additional orthonormalization of R, the K matrix is very close to the original one, and the R matrix differs only a tiny bit (error of the amount of 10^-3 rad)

        Eigen::Matrix3d P = Eigen::Matrix3d::Identity().colwise().reverse();
        Eigen::LLT<Eigen::Matrix<double, 3, 3> > LLTSolver(
                P * cvM.block<3, 3>(0, 0) * cvM.block<3, 3>(0, 0).transpose() * P);

        cvK = P * LLTSolver.matrixL() * P;

        auto iK = cvK.inverse();

//        std::cout << "iK = " << iK << std::endl;

        cvR = iK * cvM.block<3, 3>(0, 0);
        cvT = iK * cvM.block<3, 1>(0, 3);


//        std::cout << "DIFFCMV = " << cvM.block<3, 3>(0, 0) - cvK*cvR << std::endl;



//        /**ORTHONORMALIZATION OF R**/

//        double error = cvR.col(1).dot(cvR.col(0));
//        auto temp = cvR.col(0);

//        //Correct x and y the same way
//        cvR.col(0) = cvR.col(0) - error / 2 * cvR.col(1);
//        cvR.col(1) = cvR.col(1) - error / 2 * temp;
//        cvR.col(0) = cvR.col(0) / cvR.col(0).norm();

//        //Do a final orthonormalization because the first one is not very precise
//        cvR.col(1) = cvR.col(1) - cvR.col(0) * cvR.col(1).dot(cvR.col(0));
//        cvR.col(1) = cvR.col(1) / cvR.col(1).norm();

//        //Compute z
//        cvR.col(2) = cvR.col(0).cross(cvR.col(1));

        //Extrinsic
        Vector3 camera_pos = Vector3(cvT(0, 0), cvT(1, 0), cvT(2, 0)) * 1.0;

//        Mat3x3d R;
        for (unsigned j = 0; j < 3; j++)
        {
            for (unsigned i = 0; i < 3; i++)
            {
                Rcam[j][i] = cvR(i, j);
            }
        }
//        Quatd camera_ori;
//        camera_ori.fromMatrix(R);
//        camera_ori *= Quat(Vector3(0, 1, 0), -M_PI) * Quat(Vector3(0, 0, 1), -M_PI);

//        camera_ori.toMatrix(Rcam);
//        Mat3x3d iRcam = Rcam.transposed();

        Pcam = -Rcam * camera_pos;

        for (unsigned j = 0; j < 3; j++) {
            for (unsigned i = 0; i < 3; i++) {
                K[j][i] = cvK(j,i);
            }
        }
    }

    static void build_opengl_projection_matrix(const Mat3x3d & cvK,double * MP, unsigned width, unsigned height, double znear = 1.0, double zfar = 1000.0,double x0 = 0.0,double y0 = 0.0) {
        //Intrinsic
        // see https://strawlab.org/2011/11/05/augmented-reality-with-OpenGL

        MP[0*4+0] = 2.0 * cvK[0][0] / width;
        MP[1*4+0] = -2.0 * cvK[0][1] / width;
        MP[2*4+0] = (width - 2.0 * cvK[0][2] + 2.0*x0) / width;;
        MP[3*4+0] = 0;

        MP[0*4+1] = 0;

        MP[1*4+1] = 2.0 * cvK[1][1] / height;
        MP[2*4+1] = (-1.0 * height + 2.0 * cvK[1][2] + 2.0*y0) / height;

//        MP[1*4+1] = -2.0 * cvK[1][1] / height;
//        MP[2*4+1] = (height - 2.0 * cvK[1][2] + 2.0*y0) / height;

        MP[3*4+1] = 0;

        MP[0*4+2] = 0;
        MP[1*4+2] = 0;
        MP[2*4+2] = -(zfar + znear) / (zfar - znear);
        MP[3*4+2] = (-2.0 * znear * zfar) / (zfar - znear);

        MP[0*4+3] = 0;
        MP[1*4+3] = 0;
        MP[2*4+3] = -1;
        MP[3*4+3] = 0;
    }

    static void build_opengl_modelview_matrix(const Vector3 & Pcam, const Mat3x3d & Rcam,double * MM) {
        Quat camera_ori;
        camera_ori.fromMatrix(Rcam);
        camera_ori.normalize();

        Vec3d x = camera_ori.rotate(Vec3d(1,0,0));
        Vec3d y = camera_ori.rotate(Vec3d(0,1,0));
        Vec3d z = camera_ori.rotate(Vec3d(0,0,1));

        //Flip y and y for opengl convention
        y *= -1;
        z *= -1;

        Mat3x3d M;
        M[0][0] = x[0];M[0][1] = x[1];M[0][2] = x[2];
        M[1][0] = y[0];M[1][1] = y[1];M[1][2] = y[2];
        M[2][0] = z[0];M[2][1] = z[1];M[2][2] = z[2];

        Vec3d ogl_pos = camera_ori.inverseRotate(Pcam);

        //flip X for opengl convention
        ogl_pos[0] *= -1;

        //Compute transpose for opengl convention
        for (unsigned int j = 0; j < 3; j++)
        {
            for (unsigned int i = 0; i < 3; i++)
            {
                MM[i*4+j] = M[j][i];
            }

            MM[3*4+j] = ogl_pos[j];
            MM[j*4+3] = 0;
        }
        MM[3*4+3] = 1.0;
    }

    void decompose(double * MP, double * MM, unsigned width, unsigned height, double zNear = 1.0, double zFar = 1000.0) const {
        const Mat3x4d &M = m_projectionMatrix;

        if (width == 0) return;
        if (height == 0) return;
        if (M[0].norm() + M[1].norm() + M[2].norm() == 0.0) return;

        Mat3x3d cvK;
        Vector3 Pcam;
        Mat3x3d Rcam;

        decompose(Pcam,Rcam,cvK);
        build_opengl_modelview_matrix(Pcam,Rcam,MM);
        build_opengl_projection_matrix(cvK,MP,width,height,zNear,zFar);
    }


private:
    Mat3x4d m_projectionMatrix;
};

}
}
