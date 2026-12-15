#pragma once
#include <memory>
#include <qmetatype.h>
#include <qpixmap.h>
#include <algorithm>

class Histogram {
public:
    Histogram(unsigned int _histogram_array[256], QColor _color) {
        std::copy(_histogram_array, _histogram_array + 256, &histogram_array[0]);
        color = _color;
    }
    std::unique_ptr<QImage> GetPixmap();
private:
    unsigned int histogram_array[256] = {};
    QColor color;
};