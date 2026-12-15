#pragma once
#include <memory>

#include "i_filter.h"
#include "../../Model/histogram.h"

class IFilterRegion;
class QImage;
class AbstractMatrixFilter;

struct Histograms {
    Histogram RedHistogram;
    Histogram GreenHistogram;
    Histogram BlueHistogram;
    Histogram LightnessHistogram;
};

struct RgbChannelsApplication {
    bool Red;
    bool Green;
    bool Blue;
};


class RgbFilter : public IFilter {
public:
    std::unique_ptr<QImage> ApplyFilter(const QImage *input_image, const IFilterRegion *far,
        AbstractMatrixFilter *matrix_filter, const RgbChannelsApplication rgbChannels) const override;
    Histograms GetHistograms(const QImage *result_image, const IFilterRegion *far);
};

