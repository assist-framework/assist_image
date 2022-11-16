//#pragma once
//
//#include <memory>
//#include <vector>
//#include <cstring>
//#include <ros2/flow/data/Data.h>
//#include <ros2/flow/BaseObject.h>
//#include <ros2/flow/type/Quat.h>
//#include <ros2/flow/type/Vec.h>
//
//namespace ros2::image {
//
//
//    class ImageTransform {
//    public:
//        void setPos(const Vector3 & p) { m_position = p; }
//
//        void setScale(const Vector3 & s) { m_scale = s; }
//
//        void setOrientation(const Quat & q) { m_orientation = q; }
//
//        Vector3 getPos() const { return m_position; }
//
//        Vector3 getScale() const { return m_scale; }
//
//        Quat getOrientation() const { return m_orientation; }
//
//    private:
//        Vector3 m_position;
//        Vector3 m_scale;
//        Quat m_orientation;
//
//
//    };
//
//    inline std::istream& operator >> ( std::istream& in, ImageTransform & data)
//    {
//        Vec3d pose;
//        Vec3d scale;
//        Quat orientation;
//
//        in >> pose >> scale >> orientation;
//
//        data.setOrientation(orientation);
//        data.setPos(pose);
//        data.setScale(scale);
//
//        return in;
//    }
//
//    inline std::ostream& operator << (std::ostream& out, const ImageTransform & data)
//    {
//        return  out << data.getPos()<<' ' << data.getScale()<<' ' << data.getOrientation();
//    }
//
//
//}
