#pragma once

#include <memory>
#include <vector>
#include <cstring>
#include <assist/core/model/nodes/DataNode.h>
#include <assist/core/type/Quat.h>
#include <assist/core/type/Vec.h>

namespace assist::image {


    class ImageTransform {
    public:
        void setPos(const Vec3d & p) { m_position = p; }

        void setScale(const Vec3d & s) { m_scale = s; }

        void setOrientation(const Quat & q) { m_orientation = q; }

        Vec3d getPos() const { return m_position; }

        Vec3d getScale() const { return m_scale; }

        Quat getOrientation() const { return m_orientation; }

    private:
        Vec3d m_position;
        Vec3d m_scale;
        Quat m_orientation;


    };

    inline std::istream& operator >> ( std::istream& in, ImageTransform & data)
    {
        Vec3d pose;
        Vec3d scale;
        Quat orientation;

        in >> pose >> scale >> orientation;

        data.setOrientation(orientation);
        data.setPos(pose);
        data.setScale(scale);

        return in;
    }

    inline std::ostream& operator << (std::ostream& out, const ImageTransform & data)
    {
        return  out << data.getPos()<<' ' << data.getScale()<<' ' << data.getOrientation();
    }


}
