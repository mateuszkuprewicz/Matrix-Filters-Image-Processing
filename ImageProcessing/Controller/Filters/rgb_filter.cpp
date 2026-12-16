#include "rgb_filter.h"
#include "../../Model/FilterRange/i_filter_region.h"
#include "../../Model/MatrixFilter/abstract_matrix_filter.h"
#include <QImage>

std::unique_ptr<QImage> RgbFilter::ApplyFilter(const QImage *input_image, const IFilterRegion *far,
         AbstractMatrixFilter *matrix_filter, const RgbChannelsApplication rgbChannels) const {

        std::unique_ptr<QImage> resultImage = std::make_unique<QImage>();
        *resultImage = input_image->copy();

        auto bounding_box = far->BoundingBox(input_image->size());
        auto xMin = bounding_box[0].first;
        auto yMin = bounding_box[0].second;
        auto xMax = bounding_box[3].first;
        auto yMax = bounding_box[3].second;

        unsigned int redInputPixels[3][3];
        unsigned int greenInputPixels[3][3];
        unsigned int blueInputPixels[3][3];


        for (unsigned int y = yMin; y <= yMax; y++) {
                for (unsigned int x = xMin; x <= xMax; x++) {
                        if (!far->IsInRegion(x, y, input_image->size())) continue;

                        for (int i = -1; i <= 1; i++) {
                                for (int j = -1; j <= 1; j++) {
                                        if (static_cast<int>(y)+i < 0 || static_cast<int>(y)+i >= input_image->height() || static_cast<int>(x)+j < 0 || static_cast<int>(x)+j >= input_image->width()) {
                                                if (rgbChannels.Red)
                                                        redInputPixels[1+i][1+j] = 0;
                                                if (rgbChannels.Green)
                                                        greenInputPixels[1+i][1+j] = 0;
                                                if (rgbChannels.Blue)
                                                        blueInputPixels[1+i][1+j] = 0;
                                        }
                                        else {
                                                QRgb rgb = input_image->pixel(
                                                        static_cast<int>(x) + j, static_cast<int>(y) + i);
                                                if (rgbChannels.Red)
                                                        redInputPixels[1+i][1+j] = qRed(rgb);
                                                if (rgbChannels.Green)
                                                        greenInputPixels[1+i][1+j] = qGreen(rgb);
                                                if (rgbChannels.Blue)
                                                        blueInputPixels[1+i][1+j] = qBlue(rgb);
                                        }
                                }
                        }
                        int newRedValue, newGreenValue, newBlueValue;
                        QRgb middle_pixel_color = input_image->pixel(static_cast<int>(x),static_cast<int>(y));
                        if (rgbChannels.Red)
                                newRedValue = static_cast<int>(matrix_filter->CalculateMiddlePixel(redInputPixels));
                        else
                                newRedValue = qRed(middle_pixel_color);
                        if (rgbChannels.Green)
                                newGreenValue = static_cast<int>(matrix_filter->CalculateMiddlePixel(greenInputPixels));
                        else
                                newGreenValue = qGreen(middle_pixel_color);
                        if (rgbChannels.Blue)
                                newBlueValue = static_cast<int>(matrix_filter->CalculateMiddlePixel(blueInputPixels));
                        else
                                newBlueValue = qBlue(middle_pixel_color);
                        resultImage->setPixel(static_cast<int>(x), static_cast<int>(y), qRgba(newRedValue, newGreenValue,
                                newBlueValue, qAlpha(middle_pixel_color)));
                }
        }
        return resultImage;
}

Histograms RgbFilter::GetHistograms(const QImage *result_image, const IFilterRegion *far) {
        unsigned int red[256] = {};
        unsigned int green[256] = {};
        unsigned int blue[256] = {};
        unsigned int lightness[256] = {};

        auto bounding_box = far->BoundingBox(result_image->size());
        auto xMin = bounding_box[0].first;
        auto yMin = bounding_box[0].second;
        auto xMax = bounding_box[3].first;
        auto yMax = bounding_box[3].second;

        for (unsigned int y = yMin; y <= yMax; ++y) {
                for (unsigned int x = xMin; x <= xMax; ++x) {
                        if (!far->IsInRegion(x, y, result_image->size())) continue;

                        QRgb rgb = result_image->pixel(static_cast<int>(x), static_cast<int>(y));
                        int r = qRed(rgb);
                        int g = qGreen(rgb);
                        int b = qBlue(rgb);
                        int l = qGray(r, g, b); // lub (r + g + b) / 3

                        ++red[r];
                        ++green[g];
                        ++blue[b];
                        ++lightness[l];
                }
        }

        return Histograms{
                Histogram(red, Qt::red),
                Histogram(green, Qt::green),
                Histogram(blue, Qt::blue),
                Histogram(lightness, Qt::black)
            };
}
