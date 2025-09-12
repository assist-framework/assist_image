#pragma once

#include <assist/core/model/Base.h>
#include <assist/core/type/Vec.h>
#include <assist/core/model/nodes/TaskNode.h>
#include <assist/image/data/ImageData.h>
#include <assist/core/model/TaskPolicy.h>
#include <assist/core/type/DataListOption.h>
#include <assist/core/components/RTScheduler.h>

#include <fstream>
#include <string>
#include <vector>

namespace assist::image {

class ImageExport : public core::TaskNode {
public:
    core::DataLinkIn<assist::image::BufferImageData> d_in_image;
    SignalIn<core::RTEvent> d_scheduler;

    // If your framework uses a different parameter type, adapt these two lines.
    Params<std::string> p_pth;

    ImageExport()
        : d_in_image(initLink(&d_in_image, "image", "Image input"))
        , d_scheduler(initSignal(&d_scheduler, "scheduler", "Scheduler"))
        , p_pth(initParams(&p_pth, "path", "Output image path (PGM/PPM or directory)"))
    {
        installTask("export_image", std::bind(&ImageExport::execute, this, std::placeholders::_1))
            .addRequirements(core::TaskRequirement_Connected::create({&d_in_image}))
            // Trigger on image or scheduler events. Path change is handled by internal check.
            .addInputs(core::TaskInput_OnConnection::create({&d_in_image, &d_scheduler}));
    }

    void execute(core::TaskEvent *) {
        p_pth.setValueString("/home/barkati/work2/assist/assist/image/assist_us/images/test.pgm");

        std::cout << "Image exported to the following path: "<< p_pth.getValueString()<<std::endl;
        const assist::image::BaseImageData & image = d_in_image.getValue();

        // Do nothing if no valid image
        if (image.empty() || image.width() == 0 || image.height() == 0 || image.volumeDepth() == 0) {
            return;
        }

        // Read current path param
        const std::string path = getPathParam();
        if (path.empty()) {
            return; // no path set
        }

        // Only save once per new path value
        if (path == m_lastSavedPath) {
            return;
        }

        // Only support 8-bit images (depth == 1) and single slice for now
        if (image.depth() != 1 || image.volumeDepth() != 1) {
            // Unsupported format; skip silently (or add logging if available)
            return;
        }

        // Decide format based on extension or channels
        const auto ext = toLower(getExtension(path));
        bool ok = false;
        if (ext == ".pgm" || image.channels() == 1) {
            ok = savePGM(path, image);
        } else {
            // Default to PPM for color
            ok = savePPM(path, image);
        }

        if (ok) {
            m_lastSavedPath = path;
        }
    }

private:
    std::string m_lastSavedPath;

    // If Param API differs, customize this accessor.
    std::string getPathParam() const {
        // Assuming Param<T>::getValue()
        return p_pth.getValue();
    }

    static std::string getExtension(const std::string& p) {
        auto pos = p.find_last_of('.');
        if (pos == std::string::npos) return {};
        return p.substr(pos);
    }

    static std::string toLower(std::string s) {
        for (auto &c : s) c = static_cast<char>(::tolower(static_cast<unsigned char>(c)));
        return s;
    }

    static bool savePGM(const std::string& path, const assist::image::BaseImageData& img) {
        const unsigned w = img.width();
        const unsigned h = img.height();
        const unsigned c = img.channels();
        const unsigned d = img.depth(); // already checked == 1

        if (w == 0 || h == 0) return false;

        std::ofstream out(path, std::ios::binary);
        if (!out) return false;

        out << "P5\n" << w << " " << h << "\n255\n";

        const unsigned char* src = img.data();
        const size_t rowStride = static_cast<size_t>(w) * c * d;

        if (c == 1) {

            for (unsigned y = 0; y < h; ++y) {
                const unsigned char* row = src + y * rowStride;
                out.write(reinterpret_cast<const char*>(row), w);
            }
        } else {
            // we use first channel only
            std::vector<unsigned char> rowBuf(w);
            for (unsigned y = 0; y < h; ++y) {
                const unsigned char* row = src + y * rowStride;
                for (unsigned x = 0; x < w; ++x) {
                    rowBuf[x] = row[x * c]; // take channel 0
                }
                out.write(reinterpret_cast<const char*>(rowBuf.data()), rowBuf.size());
            }
        }

        return static_cast<bool>(out);
    }

    static bool savePPM(const std::string& path, const assist::image::BaseImageData& img) {
        const unsigned w = img.width();
        const unsigned h = img.height();
        const unsigned c = img.channels();
        const unsigned d = img.depth(); // already checked == 1

        if (w == 0 || h == 0) return false;

        std::ofstream out(path, std::ios::binary);
        if (!out) return false;

        out << "P6\n" << w << " " << h << "\n255\n";

        const unsigned char* src = img.data();
        const size_t rowStride = static_cast<size_t>(w) * c * d;

        if (c == 3) {
            for (unsigned y = 0; y < h; ++y) {
                const unsigned char* row = src + y * rowStride;
                out.write(reinterpret_cast<const char*>(row), static_cast<std::streamsize>(w * 3));
            }
        } else {
            // converting to RGB (ignore extra channels, replicate if grayscale)
            std::vector<unsigned char> rowBuf(static_cast<size_t>(w) * 3);
            for (unsigned y = 0; y < h; ++y) {
                const unsigned char* row = src + y * rowStride;
                for (unsigned x = 0; x < w; ++x) {
                    const unsigned char* pix = row + x * c;
                    unsigned char r, g, b;
                    if (c >= 3) { r = pix[0]; g = pix[1]; b = pix[2]; }
                    else { r = g = b = pix[0]; } // grayscale -> RGB
                    size_t o = static_cast<size_t>(x) * 3;
                    rowBuf[o + 0] = r;
                    rowBuf[o + 1] = g;
                    rowBuf[o + 2] = b;
                }
                out.write(reinterpret_cast<const char*>(rowBuf.data()), static_cast<std::streamsize>(rowBuf.size()));
            }
        }

        return static_cast<bool>(out);
    }
};

}
