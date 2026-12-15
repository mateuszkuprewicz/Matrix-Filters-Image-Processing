#pragma once
#include "i_filter_region.h"

class WholeImageFilter : public IFilterRegion {
public:
    std::array<std::pair<unsigned int, unsigned int>, 4> BoundingBox(QSize) const override;
    bool IsInRegion(unsigned int x, unsigned int y, QSize) const override;
};