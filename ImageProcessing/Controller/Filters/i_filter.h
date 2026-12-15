#pragma once
#include <memory>
#include <QImage>

class AbstractMatrixFilter;
struct RgbChannelsApplication;
class IFilterRegion;

class IFilter {
public:
    virtual std::unique_ptr<QImage> ApplyFilter(const QImage *input_image, const IFilterRegion *far,
                                        AbstractMatrixFilter *matrix_filter,
                                        const RgbChannelsApplication rgbChannels) const = 0;
protected:
    virtual ~IFilter() = default;
};
