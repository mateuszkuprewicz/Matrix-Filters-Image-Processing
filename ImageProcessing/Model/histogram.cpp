#include "histogram.h"
#include "../../../consts.h"

std::unique_ptr<QImage> Histogram::GetPixmap() {
    std::unique_ptr<QImage> graph = std::make_unique<QImage>(GraphSize, QImage::Format_RGB32);
    graph->fill(Qt::white);
    float maxForScale = -1;
    for (int i = 0; i < 256; i++) {
        if (static_cast<float>(histogram_array[i]) > maxForScale)
            maxForScale = static_cast<float>(histogram_array[i]);
    }
    for (int i = 0; i < 256; i++) {
        int h = static_cast<int>(static_cast<float>(histogram_array[i])/maxForScale * 255);
        for (int j = 1; j <= h; j++) {
            graph->setPixelColor(i, 255-j, color);
        }
    }
    return graph;
}