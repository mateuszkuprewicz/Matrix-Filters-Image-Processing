#pragma once
#include "abstract_matrix_filter.h"
class BlurMatrixFilter : public AbstractMatrixFilter {
public:
    BlurMatrixFilter() {
        matrixFilter = {{{1.0f,1.0f,1.0f}, {1.0f,1.0f,1.0f}, {1.0f,1.0f,1.0f}}};
        divider = 9.0f;
    };
};