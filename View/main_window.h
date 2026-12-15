#pragma once
#include <QApplication>
#include <QMainWindow>
#include <QPoint>

class ImageWindow;

class MainWindow : public QMainWindow{
public:
    MainWindow(QWidget* parent = nullptr);
private:
    std::unique_ptr<QImage> image = nullptr;
    void openImage();
    ImageWindow *image_window;

    std::unique_ptr<QImage> red_histogram = nullptr;
    std::unique_ptr<QImage> green_histogram = nullptr;
    std::unique_ptr<QImage> blue_histogram = nullptr;
    std::unique_ptr<QImage> lightness_histogram = nullptr;

    QPoint region_center = QPoint(0, 0);
};