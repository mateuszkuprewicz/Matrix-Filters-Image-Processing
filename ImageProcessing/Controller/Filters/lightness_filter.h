#pragma once
#include "i_filter.h"
#include "../../Model/histogram.h"

class LightnessFilter : public IFilter {
public:
    std::unique_ptr<QImage> ApplyFilter(const QImage *input_image, const IFilterRegion *far,
                                        AbstractMatrixFilter *matrix_filter,
                                        const RgbChannelsApplication rgbChannels) const override;

    Histogram GetHistogram(const QImage *result_image, const IFilterRegion *far) const;
};