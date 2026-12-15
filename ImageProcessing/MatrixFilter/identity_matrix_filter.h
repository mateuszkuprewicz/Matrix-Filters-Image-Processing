#pragma once
#include "abstract_matrix_filter.h"

class IdentityMatrixFilter : public AbstractMatrixFilter {
public:
    IdentityMatrixFilter() {
        matrixFilter = {{{0.0f,0.0f,0.0f}, {0.0f,1.0f,0.0f}, {0.0f,0.0f,0.0f}}};
    };
};
