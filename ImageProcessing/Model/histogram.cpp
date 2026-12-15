#include "histogram.h"
#include "../../../consts.h"

std::unique_ptr<QImage> Histogram::GetPixmap() {
    std::unique_ptr<QImage> graph = std::make_unique<QImage>(GraphSize, QImage::Format_RGB32);
    for (int i = 0; i < 256; i++) {
        for (int j = 0; j <= histogram_array[i]; j++) {
            graph->setPixelColor(i, j, color);
        }
    }
    return graph;
}