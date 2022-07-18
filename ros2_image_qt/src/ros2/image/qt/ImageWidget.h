#pragma once

#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QApplication>
#include <QtWidgets/QApplication>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QMenuBar>
#include <QTimer>
#include <QLabel>
#include <QMouseEvent>
#include <ros2/image/ImageData.h>
#include <ros2/flow/data/Data.h>
#include <ros2/flow/qt/DataWidget.h>

namespace ros2::image::qt {

class QImageWidget : public QLabel {
    Q_OBJECT
public:

    typedef DataImage MyData;

    QImageWidget(flow::qt::DataWidget * parent,const MyData& /*data*/)
    : QLabel(parent)
    {
        QLabel::setScaledContents(true);
        setSizePolicy( QSizePolicy::MinimumExpanding,QSizePolicy::Expanding);

//    , m_data(data)
//        m_format=QImage::Format_Invalid;
    }

    void readFromData(const MyData& data) {
        const InternalImageData::SPtr & data_img = data.getBaseValue();

        if (data_img == NULL) return;

        if (data_img->width()*data_img->height()== 0) return;

//        QImage::Format format = getFormat<T>();

//        CImg<T> img_copy = data_img; // need a copy because the pixam modify the data
//        img_copy.permute_axes("cxyz");

//        ImageData::SPtr img_copy = data_img->copy();

        QImage::Format format;
        if (data_img->channels() == 1) format = QImage::Format_Grayscale8;
        else if (data_img->channels() == 3) format = QImage::Format_RGB888;
        else if (data_img->channels() == 4) format = QImage::Format_RGBA8888;
        else format = QImage::Format_ARGB32;

//        Format_RGB888
//        std::cout << "DEPTH = " << img_copy.spectrum() << std::endl;;

        QPixmap p;
        p.convertFromImage(QImage (data_img->data(),
                                   data_img->width(),
                                   data_img->height(),
                                   format));

        setPixmap(p);
    }

    void writeToData(MyData& /*d*/) {}

//    void mousePressEvent(QMouseEvent* event) {
//        std::cout << "PRESSED" << std::endl;
//        if (m_format == QImage::Format_Invalid) m_format = QImage::Format_Mono;
//        else if (m_format == QImage::Format_Mono) m_format = QImage::Format_MonoLSB;
//        else if (m_format == QImage::Format_MonoLSB) m_format = QImage::Format_Indexed8;
//        else if (m_format == QImage::Format_Indexed8) m_format = QImage::Format_RGB32;
//        else if (m_format == QImage::Format_RGB32) m_format = QImage::Format_ARGB32;
//        else if (m_format == QImage::Format_ARGB32) m_format = QImage::Format_ARGB32_Premultiplied;
//        else if (m_format == QImage::Format_ARGB32_Premultiplied) m_format = QImage::Format_RGB16;
//        else if (m_format == QImage::Format_RGB16) m_format = QImage::Format_ARGB8565_Premultiplied;
//        else if (m_format == QImage::Format_ARGB8565_Premultiplied) m_format = QImage::Format_RGB666;
//        else if (m_format == QImage::Format_RGB666) m_format = QImage::Format_ARGB6666_Premultiplied;
//        else if (m_format == QImage::Format_ARGB6666_Premultiplied) m_format = QImage::Format_RGB555;
//        else if (m_format == QImage::Format_RGB555) m_format = QImage::Format_ARGB8555_Premultiplied;
//        else if (m_format == QImage::Format_ARGB8555_Premultiplied) m_format = QImage::Format_RGB888;
//        else if (m_format == QImage::Format_RGB888) m_format = QImage::Format_RGB444;
//        else if (m_format == QImage::Format_RGB444) m_format = QImage::Format_ARGB4444_Premultiplied;
//        else if (m_format == QImage::Format_ARGB4444_Premultiplied) m_format = QImage::Format_RGBX8888;
//        else if (m_format == QImage::Format_RGBX8888) m_format = QImage::Format_RGBA8888;
//        else if (m_format == QImage::Format_RGBA8888) m_format = QImage::Format_RGBA8888_Premultiplied;
//        else if (m_format == QImage::Format_RGBA8888_Premultiplied) m_format = QImage::Format_BGR30;
//        else if (m_format == QImage::Format_BGR30) m_format = QImage::Format_A2BGR30_Premultiplied;
//        else if (m_format == QImage::Format_A2BGR30_Premultiplied) m_format = QImage::Format_RGB30;
//        else if (m_format == QImage::Format_RGB30) m_format = QImage::Format_A2RGB30_Premultiplied;
//        else if (m_format == QImage::Format_A2RGB30_Premultiplied) m_format = QImage::Format_Alpha8;
//        else if (m_format == QImage::Format_Alpha8) m_format = QImage::Format_Grayscale8;
//        else if (m_format == QImage::Format_Grayscale8) m_format = QImage::Format_RGBX64;
//        else if (m_format == QImage::Format_RGBX64) m_format = QImage::Format_RGBA64;
//        else if (m_format == QImage::Format_RGBA64) m_format = QImage::QImage::Format_RGBA64_Premultiplied;
//        else if (m_format == QImage::QImage::Format_RGBA64_Premultiplied) m_format = QImage::Format_Invalid;

//        readFromData(m_data);
//    }

//QImage::Format m_format;
//const MyData & m_data;
};

}
