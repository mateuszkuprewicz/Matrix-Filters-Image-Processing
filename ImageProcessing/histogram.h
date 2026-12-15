#pragma once
#include <memory>
#include <qmetatype.h>
#include <qpixmap.h>

class Histogram {
public:
    Histogram(unsigned int _histogram_array[256]) {
        std::copy(histogram_array, histogram_array + 256, &histogram_array[0]);
    }
    std::unique_ptr<QPixmap> GetPixmap();
private:
    unsigned int histogram_array[256] = {};
};

