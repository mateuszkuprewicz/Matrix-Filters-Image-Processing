#include "whole_image_region.h"

std::array<std::pair<unsigned int, unsigned int>, 4> WholeImageRegion::BoundingBox(QSize q) const {
    if (q.width() <= 0 || q.height() <= 0) {
        throw std::invalid_argument("Image size must be positive");
    }

    const std::pair TopLeft = { 0, 0 };
    const std::pair TopRight = { q.width() - 1, 0};
    const std::pair BottomLeft = { 0, q.height() - 1 };
    const std::pair BottomRight = { q.width() - 1, q.height() - 1 };

    return { TopLeft, TopRight, BottomLeft, BottomRight };
}

bool WholeImageRegion::IsInRegion(unsigned int x, unsigned int y, QSize q) const {
    return true;
}