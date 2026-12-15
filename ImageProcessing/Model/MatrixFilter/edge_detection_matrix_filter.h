#pragma once
#include "abstract_matrix_filter.h"

class EdgeDetectionMatrixFilter : public AbstractMatrixFilter {
public:
    EdgeDetectionMatrixFilter() {
        matrixFilter = {{{0.0f, -1.0f, 0.0f}, {0.0f, 1.0f, 0.0f}, {0.0f, 0.0f, 0.0f}}};
    }
};