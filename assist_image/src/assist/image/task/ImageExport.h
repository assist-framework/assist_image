#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/SimpleTaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>
#include <assist/core/model/tasks/TaskRequirements.h>
#include <fstream>
#include <string>
#include <vector>

namespace assist::image {

class ImageExport
    : public core::SimpleTaskNode
    , public core::TaskRequirement<core::TaskRequirement_Connected>
    , public core::TaskInput<core::TaskInput_OnSignal<core::RTEvent>>
{
public:

    core::DataLinkIn<assist::image::BufferImageData> d_in_image;
    core::Params<std::string> p_pth;

    ImageExport()
        : core::TaskInput_OnSignal<core::RTEvent>("signal")
        , d_in_image(_init("image","Input image to export"))
        , p_pth(_init("path","Output image path (PGM/PPM or directory)"))
    {
        addRequirementsConnected({&d_in_image});
        core::TaskInput_OnSignal<core::RTEvent>::setSignalName("scheduler");
    }

protected:

    void on_signal(core::RTEvent*) override {
        const assist::image::BaseImageData & image = d_in_image.getValue();
        const std::string path = p_pth.getValue();
        if (image.empty() || image.width() == 0 || image.height() == 0 || image.volumeDepth() == 0) return;
        if (path.empty() || path == m_lastSavedPath) return;
        if (image.depth() != 1 || image.volumeDepth() != 1) return;

        const auto ext = toLower(getExtension(path));
        bool ok = false;
        if (ext == ".pgm" || image.channels() == 1) ok = savePGM(path,image);
        else ok = savePPM(path,image);
        if (ok) m_lastSavedPath = path;
    }

private:

    std::string m_lastSavedPath;

    static std::string getExtension(const std::string& p) {
        auto pos = p.find_last_of('.');
        return (pos == std::string::npos) ? "" : p.substr(pos);
    }

    static std::string toLower(std::string s) {
        for (auto &c : s) c = static_cast<char>(::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    static bool savePGM(const std::string& path,const assist::image::BaseImageData& img) {
        const unsigned w = img.width(), h = img.height(), c = img.channels(), d = img.depth();
        if (w == 0 || h == 0) return false;
        std::ofstream out(path,std::ios::binary);
        if (!out) return false;
        out << "P5\n" << w << " " << h << "\n255\n";
        const unsigned char* src = img.data();
        size_t rowStride = static_cast<size_t>(w)*c*d;
        if (c == 1) for (unsigned y=0;y<h;y++) out.write(reinterpret_cast<const char*>(src+y*rowStride),w);
        else { std::vector<unsigned char> rowBuf(w); for (unsigned y=0;y<h;y++){ const unsigned char* row=src+y*rowStride; for (unsigned x=0;x<w;x++) rowBuf[x]=row[x*c]; out.write(reinterpret_cast<const char*>(rowBuf.data()),w);} }
        return static_cast<bool>(out);
    }

    static bool savePPM(const std::string& path,const assist::image::BaseImageData& img) {
        const unsigned w=img.width(),h=img.height(),c=img.channels(),d=img.depth();
        if (w==0 || h==0) return false;
        std::ofstream out(path,std::ios::binary);
        if (!out) return false;
        out << "P6\n" << w << " " << h << "\n255\n";
        const unsigned char* src = img.data();
        size_t rowStride = static_cast<size_t>(w)*c*d;
        if (c==3) for (unsigned y=0;y<h;y++) out.write(reinterpret_cast<const char*>(src+y*rowStride),w*3);
        else { std::vector<unsigned char> rowBuf(static_cast<size_t>(w)*3); for (unsigned y=0;y<h;y++){ const unsigned char* row=src+y*rowStride; for (unsigned x=0;x<w;x++){ const unsigned char* pix=row+x*c; unsigned char r,g,b; if (c>=3){r=pix[0];g=pix[1];b=pix[2];} else r=g=b=pix[0]; size_t o=static_cast<size_t>(x)*3; rowBuf[o]=r; rowBuf[o+1]=g; rowBuf[o+2]=b; } out.write(reinterpret_cast<const char*>(rowBuf.data()),rowBuf.size()); } }
        return static_cast<bool>(out);
    }
};

}
