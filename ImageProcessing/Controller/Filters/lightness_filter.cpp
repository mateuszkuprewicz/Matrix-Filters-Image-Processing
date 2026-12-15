#include "lightness_filter.h"
#include "../../Model/FilterRange/i_filter_region.h"
#include "../../Model/MatrixFilter/abstract_matrix_filter.h"
#include <QColor>
#include <algorithm>
#include "rgb_filter.h"

std::unique_ptr<QImage> LightnessFilter::ApplyFilter(const QImage *input_image, const IFilterRegion *far,
                                                     AbstractMatrixFilter *matrix_filter,
                                                     const RgbChannelsApplication /*rgbChannels*/) const {
    auto resultImage = std::make_unique<QImage>(input_image->copy());

    auto bounding_box = far->BoundingBox(input_image->size());
    auto xMin = bounding_box[0].first;
    auto yMin = bounding_box[0].second;
    auto xMax = bounding_box[3].first;
    auto yMax = bounding_box[3].second;

    unsigned int valueInputPixels[3][3];

    for (unsigned int y = yMin; y <= yMax; ++y) {
        for (unsigned int x = xMin; x <= xMax; ++x) {
            if (!far->IsInRegion(x, y, input_image->size())) continue;

            for (int i = -1; i <= 1; ++i) {
                for (int j = -1; j <= 1; ++j) {
                    const int ny = static_cast<int>(y) + i;
                    const int nx = static_cast<int>(x) + j;

                    if (ny < 0 || ny >= input_image->height() || nx < 0 || nx >= input_image->width()) {
                        valueInputPixels[1 + i][1 + j] = 0;
                    } else {
                        const QRgb rgb = input_image->pixel(nx, ny);
                        valueInputPixels[1 + i][1 + j] = static_cast<unsigned int>(
                            std::max({qRed(rgb), qGreen(rgb), qBlue(rgb)})
                        );
                    }
                }
            }

            const int newValue = static_cast<int>(matrix_filter->CalculateMiddlePixel(valueInputPixels));
            const QRgb middle_pixel_color = input_image->pixel(static_cast<int>(x), static_cast<int>(y));

            QColor color = QColor::fromRgba(middle_pixel_color);
            int h, s, v, a;
            color.getHsv(&h, &s, &v, &a);
            color.setHsv(h, s, newValue, a);

            resultImage->setPixel(static_cast<int>(x), static_cast<int>(y), color.rgba());
        }
    }

    return resultImage;
}

Histogram LightnessFilter::GetHistogram(const QImage *result_image, const IFilterRegion *far) const {
    unsigned int lightness[256] = {};

    auto bounding_box = far->BoundingBox(result_image->size());
    auto xMin = bounding_box[0].first;
    auto yMin = bounding_box[0].second;
    auto xMax = bounding_box[3].first;
    auto yMax = bounding_box[3].second;

    for (unsigned int y = yMin; y <= yMax; ++y) {
        for (unsigned int x = xMin; x <= xMax; ++x) {
            if (!far->IsInRegion(x, y, result_image->size())) continue;

            const QRgb rgb = result_image->pixel(static_cast<int>(x), static_cast<int>(y));
            const int v = std::max({qRed(rgb), qGreen(rgb), qBlue(rgb)});
            ++lightness[v];
        }
    }

    return Histogram(lightness, Qt::black);
}