#pragma once
#include <QImage>
#include "FilterRange/i_filter_application_range.h"
#include "MatrixFilter/abstract_matrix_filter.h"

class InputData {
public:
    InputData();
    std::unique_ptr<QImage> Image;
    std::unique_ptr<IFilterApplicationRange> Far;
    std::unique_ptr<AbstractMatrixFilter> Filter;
    float Divider;
    int Shift;
};