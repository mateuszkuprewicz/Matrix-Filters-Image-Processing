#pragma once
#include <QImage>
#include <vector>
#include <functional>

class IFilterRegion {
    public:
        virtual std::array<std::pair<unsigned int, unsigned int>, 4> BoundingBox(QSize) const = 0;
        virtual bool IsInRegion(unsigned int x, unsigned int y, QSize) const = 0;
        virtual ~IFilterRegion() = default;
};

enum RegionFilterType {
    whole_region,
    round_region
};