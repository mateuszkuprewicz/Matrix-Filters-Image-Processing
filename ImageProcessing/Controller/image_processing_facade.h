#pragma once
#include "../Model/FilterRange/i_filter_region.h"
#include "../Model/MatrixFilter/abstract_matrix_filter.h"
#include "Filters/rgb_filter.h"

enum ImageProcessingState {
    Lightness,
    Rgb
};

class ImageProcessingFacade {
public:
    ImageProcessingFacade();
    void ApplyFilter();
    void SetImage(QImage image);
    void SetFilterRegion(RegionFilterType);
    void SetFilterType(MatrixFilterType);
    void SetOwnFilterType(std::array<std::array<float,3>,3> _matrixFilter);
    void SetDivider();
    void SetShift();
    void ChangeState(ImageProcessingState);
private:
    std::unique_ptr<QImage> image;
    std::unique_ptr<IFilterRegion> filterRegion;
    std::unique_ptr<AbstractMatrixFilter> filterMatrix;
    ImageProcessingState state;
    RgbChannelsApplication affectedRgbChannels;
};

