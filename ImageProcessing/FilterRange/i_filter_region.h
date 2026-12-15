#pragma once
#include <QImage>
#include <vector>
#include <functional>

class IFilterRegion {
    public:
        virtual std::array<std::pair<unsigned int, unsigned int>, 4> BoundingBox(QSize) const = 0;
        virtual bool IsInRegion(unsigned int y, unsigned int x, QSize) const = 0;
        virtual ~IFilterRegion() = default;
};


