#pragma once
#include "abstract_matrix_filter.h"

class SharpeningMatrixFilter : public AbstractMatrixFilter {
    public:
    SharpeningMatrixFilter() {
        matrixFilter = {{{0.0f, -1.0f, 0.0f}, {-1.0f, 5.0f, -1.0f}, {0.0f, -1.0f, 0.0f}}};
    }
};