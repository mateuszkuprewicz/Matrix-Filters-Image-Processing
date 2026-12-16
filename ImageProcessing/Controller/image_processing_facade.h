#pragma once
#include "output_data.h"
#include "../Model/FilterRange/i_filter_region.h"
#include "../Model/MatrixFilter/abstract_matrix_filter.h"
#include "Filters/rgb_filter.h"
#include  "Filters/lightness_filter.h"

enum ImageProcessingState {
    Lightness,
    Rgb
};

class ImageProcessingFacade {
public:
    ImageProcessingFacade();
    std::unique_ptr<OutputData> ApplyFilter();
    void SetImage(QImage* image);
    void SetFilterRegion(RegionFilterType);
    void SetFilterRegionRadius(unsigned int radius);
    void SetFilterRegionCenter(int x, int y);
    void SetFilterType(MatrixFilterType);
    void SetOwnFilterType(std::array<std::array<float,3>,3> _matrixFilter);
    void SetDivider(float);
    void SetShift(int);
    void SetRedChannel(bool enabled);
    void SetGreenChannel(bool enabled);
    void SetBlueChannel(bool enabled);

    void ChangeState(ImageProcessingState);

private:
    QImage* image;
    std::unique_ptr<IFilterRegion> filterRegion;
    std::unique_ptr<AbstractMatrixFilter> filterMatrix;
    ImageProcessingState state;
    RgbChannelsApplication affectedRgbChannels;
    RgbFilter rgbFilter;
    LightnessFilter lightnessFilter;
};

