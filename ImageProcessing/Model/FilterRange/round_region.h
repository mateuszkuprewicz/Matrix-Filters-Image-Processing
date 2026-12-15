#pragma once
#include "i_filter_region.h"

class RoundRegion : public IFilterRegion {
public:
    RoundRegion(int x_center, int y_center, int _radius) {
        center[0] = x_center;
        center[1] = y_center;
        radius = _radius;
    }
    std::array<std::pair<unsigned int, unsigned int>, 4> BoundingBox(QSize) const override;
    bool IsInRegion(unsigned int x, unsigned int y, QSize) const override;
    void SetCenter(unsigned int x, unsigned int y) {center = {x,y};}
    void SetRadius(unsigned int _radius) {radius = _radius;}

private:
    std::array<unsigned int, 2> center = {};
    unsigned int radius;
};