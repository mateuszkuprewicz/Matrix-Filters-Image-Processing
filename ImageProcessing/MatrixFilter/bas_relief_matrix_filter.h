#pragma once
#include "abstract_matrix_filter.h"

class BasReliefMatrixFilter : public AbstractMatrixFilter {
public:
    BasReliefMatrixFilter() {
        matrixFilter = {{{-1.0f, -1.0f, 0.0f}, {-1.0f, 1.0f, 1.0f}, {0.0f, 1.0f, 1.0f}}};
    }
};