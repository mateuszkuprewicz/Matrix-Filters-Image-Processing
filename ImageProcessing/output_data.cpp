#include "output_data.h"

OutputData::OutputData(std::unique_ptr<QImage> image, std::unique_ptr<Histogram> lightness_histogram,
        std::unique_ptr<Histogram> red_histogram, std::unique_ptr<Histogram> green_histogram,
        std::unique_ptr<Histogram> blue_histogram) {
    Image = std::move(image);
    LightnessHistogram = std::move(lightness_histogram);
    RedHistogram = std::move(red_histogram);
    GreenHistogram = std::move(green_histogram);
    BlueHistogram = std::move(blue_histogram);
}