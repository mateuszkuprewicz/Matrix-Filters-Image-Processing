#pragma once
#include <QImage>
#include <vector>

class IFilterApplicationRange {
    public:
        virtual std::vector<int[2]> affected_points(QImage* image) = 0;
        virtual ~IFilterApplicationRange() = default;
};


