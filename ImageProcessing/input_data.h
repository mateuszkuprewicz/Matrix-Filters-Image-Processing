#pragma once
#include <QImage>
#include "FilterRange/i_filter_region.h"
#include "MatrixFilter/abstract_matrix_filter.h"

class InputData {
public:
    InputData();
    std::unique_ptr<QImage> Image;
    std::unique_ptr<IFilterRegion> Far;
    std::unique_ptr<AbstractMatrixFilter> Filter;
    float Divider;
    int Shift;
};