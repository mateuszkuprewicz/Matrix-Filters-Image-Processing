#pragma once
#include "abstract_matrix_filter.h"

class OwnMatrixFilter : public AbstractMatrixFilter {
public:
    OwnMatrixFilter(std::array<std::array<float,3>,3> _matrixFilter) {
        matrixFilter = _matrixFilter;
        float temp_divider = 0.0f;
        for (int i = 0; i < 3; i++) {
            for (int j = 0; j < 3; j++) {
                temp_divider+=matrixFilter[i][j];
            }
        }
        divider = temp_divider;
        if (std::fabs(temp_divider) < 0.001)
            divider = 1.0f;
    }
};