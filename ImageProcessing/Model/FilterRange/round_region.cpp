#include "round_region.h"
#include <algorithm>
#include <array>
#include <stdexcept>
#include <utility>
#include <QSize>

std::array<std::pair<unsigned int, unsigned int>, 4> RoundRegion::BoundingBox(QSize q) const {
        if (q.width() <= 0 || q.height() <= 0) {
                throw std::invalid_argument("Image size must be positive");
        }

        const unsigned int lastX = static_cast<unsigned int>(q.width() - 1);
        const unsigned int lastY = static_cast<unsigned int>(q.height() - 1);

        if (center[0] > lastX || center[1] > lastY) {
                throw std::out_of_range("Center value is out of range");
        }

        const unsigned int minX = (center[0] > radius) ? (center[0] - radius) : 0;
        const unsigned int minY = (center[1] > radius) ? (center[1] - radius) : 0;
        const unsigned int maxX = std::min(center[0] + radius, lastX);
        const unsigned int maxY = std::min(center[1] + radius, lastY);

        const std::pair TopLeft = { minX, minY };
        const std::pair TopRight = { maxX, minY };
        const std::pair BottomLeft = { minX, maxY };
        const std::pair BottomRight = { maxX, maxY };

        return { TopLeft, TopRight, BottomLeft, BottomRight };
}

bool RoundRegion::IsInRegion(unsigned int x, unsigned int y, QSize) const {
        if (radius < 1) return false;
        return (x - center[0])*(x - center[0]) + (y - center[1])*(y - center[1]) <= radius*radius;
}