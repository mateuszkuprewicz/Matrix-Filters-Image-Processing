#pragma once
#include <algorithm>
#include <array>
#include <cmath>

class AbstractMatrixFilter {
public:
    virtual ~AbstractMatrixFilter() = default;
    unsigned int CalculateMiddlePixel(unsigned int input[3][3]) {
        float result = 0;
        for (unsigned int i = 0; i < 3; i++) {
            for (unsigned int j = 0; j < 3; j++) {

                result = result + static_cast<float>(input[i][j]) * matrixFilter[i][j];
            }
        }
        if (std::fabs(divider) <= 0.001) divider = 1;
        return static_cast<unsigned int>(std::round(std::max(std::min((result/divider), 255.0f), 0.0f)));
    };
    void setDivider(float _divider) {
        divider = _divider;
    };
protected:
    AbstractMatrixFilter() = default;
    std::array<std::array<float,3>,3> matrixFilter = {};
    float divider = 1.0f;
};
