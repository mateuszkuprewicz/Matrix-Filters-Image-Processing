#include "image_processing_facade.h"
#include "../Model/MatrixFilter/own_matrix_filter.h"
#include "../Model/FilterRange/whole_image_region.h"
#include "../Model/FilterRange/round_region.h"
#include "../Model/MatrixFilter/identity_matrix_filter.h"
#include "../Model/MatrixFilter/blur_matrix_filter.h"
#include "../Model/MatrixFilter/sharpening_matrix_filter.h"
#include "../Model/MatrixFilter/bas_relief_matrix_filter.h"
#include "../Model/MatrixFilter/edge_detection_matrix_filter.h"

ImageProcessingFacade::ImageProcessingFacade()
    : image(nullptr),
      state(ImageProcessingState::Rgb),
      affectedRgbChannels{true, true, true} {
    SetFilterRegion(RegionFilterType::whole_region);
    SetFilterType(MatrixFilterType::Identity);
}

std::unique_ptr<OutputData> ImageProcessingFacade::ApplyFilter() {
    if (!image || !filterRegion || !filterMatrix) {
        return nullptr;
    }

    std::unique_ptr<QImage> resultImage;

    if (state == ImageProcessingState::Lightness) {
        resultImage = lightnessFilter.ApplyFilter(
            image, filterRegion.get(), filterMatrix.get(), affectedRgbChannels);
    } else {
        resultImage = rgbFilter.ApplyFilter(
            image, filterRegion.get(), filterMatrix.get(), affectedRgbChannels);
    }

    Histograms rgbHistograms = rgbFilter.GetHistograms(resultImage.get(), filterRegion.get());
    Histogram lightnessHistogram = lightnessFilter.GetHistogram(resultImage.get(), filterRegion.get());

    return std::make_unique<OutputData>(
        std::move(resultImage),
        std::make_unique<Histogram>(lightnessHistogram),
        std::make_unique<Histogram>(rgbHistograms.RedHistogram),
        std::make_unique<Histogram>(rgbHistograms.GreenHistogram),
        std::make_unique<Histogram>(rgbHistograms.BlueHistogram)
    );
}

void ImageProcessingFacade::SetImage(QImage* _image) {
    image = _image;
}

void ImageProcessingFacade::SetFilterRegion(RegionFilterType type) {
    switch (type) {
        case RegionFilterType::whole_region:
            filterRegion = std::make_unique<WholeImageRegion>();
            break;
        case RegionFilterType::round_region:
            filterRegion = std::make_unique<RoundRegion>(0,0,0);
            break;
    }
}

void ImageProcessingFacade::SetFilterType(MatrixFilterType type) {
    switch (type) {
        case MatrixFilterType::Identity:
            filterMatrix = std::make_unique<IdentityMatrixFilter>();
            break;
        case MatrixFilterType::Blur:
            filterMatrix = std::make_unique<BlurMatrixFilter>();
            break;
        case MatrixFilterType::Sharpening:
            filterMatrix = std::make_unique<SharpeningMatrixFilter>();
            break;
        case MatrixFilterType::BasRelief:
            filterMatrix = std::make_unique<BasReliefMatrixFilter>();
            break;
        case MatrixFilterType::EdgeDetection:
            filterMatrix = std::make_unique<EdgeDetectionMatrixFilter>();
            break;
    }
}

void ImageProcessingFacade::SetOwnFilterType(std::array<std::array<float, 3>, 3> _matrixFilter) {
    filterMatrix = std::make_unique<OwnMatrixFilter>(_matrixFilter);
}

void ImageProcessingFacade::SetDivider(float divider) {
    if (filterMatrix) {
        filterMatrix->setDivider(divider);
    }
}

void ImageProcessingFacade::SetShift(int shift) {
    if (filterMatrix) {
        filterMatrix->setShift(shift);
    }
}

void ImageProcessingFacade::ChangeState(ImageProcessingState newState) {
    state = newState;
}

void ImageProcessingFacade::SetFilterRegionRadius(unsigned int radius) {
    if (auto* roundRegion = dynamic_cast<RoundRegion*>(filterRegion.get())) {
        roundRegion->SetRadius(radius);
    }
}

void ImageProcessingFacade::SetFilterRegionCenter(int x, int y) {
    if (auto* roundRegion = dynamic_cast<RoundRegion*>(filterRegion.get())) {
        roundRegion->SetCenter(x, y);
    }
}

void ImageProcessingFacade::SetRedChannel(bool enabled) {
    affectedRgbChannels.Red = enabled;
}

void ImageProcessingFacade::SetGreenChannel(bool enabled) {
    affectedRgbChannels.Green = enabled;
}

void ImageProcessingFacade::SetBlueChannel(bool enabled) {
    affectedRgbChannels.Blue = enabled;
}