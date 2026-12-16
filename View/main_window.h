#pragma once
#include <QApplication>
#include <QMainWindow>
#include <QPoint>
#include <QLabel>
#include <QDoubleSpinBox>
#include <array>
#include <memory>
#include "../ImageProcessing/Controller/image_processing_facade.h"

class ImageWindow;

class MainWindow : public QMainWindow {
public:
    MainWindow(QWidget* parent = nullptr);

private:
    void openImage();
    void updateView(std::unique_ptr<OutputData> output);
    void applyFilter();
    std::array<std::array<float, 3>, 3> readOwnMatrix() const;

    ImageProcessingFacade facade;

    std::unique_ptr<QImage> image = nullptr;
    std::unique_ptr<QImage> shown_image = nullptr;
    ImageWindow *image_window = nullptr;

    std::unique_ptr<QImage> red_histogram = nullptr;
    std::unique_ptr<QImage> green_histogram = nullptr;
    std::unique_ptr<QImage> blue_histogram = nullptr;
    std::unique_ptr<QImage> lightness_histogram = nullptr;

    QLabel *lightness_label = nullptr;
    QLabel *r_label = nullptr;
    QLabel *g_label = nullptr;
    QLabel *b_label = nullptr;

    bool apply_flag;

    std::array<std::array<QDoubleSpinBox*, 3>, 3> own_matrix_spinboxes = {};
    QPoint region_center = QPoint(0, 0);
};