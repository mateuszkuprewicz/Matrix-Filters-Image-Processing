#pragma once
#include <algorithm>

class AbstractMatrixFilter {
public:
    virtual ~AbstractMatrixFilter() = default;
    virtual int CalculateMiddlePixel(unsigned int[3][3]);
private:
    float matrixFilter[3][3] = {};
};


