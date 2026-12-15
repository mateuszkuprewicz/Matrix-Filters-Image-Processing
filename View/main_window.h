#pragma once
#include <QApplication>
#include <QMainWindow>

class ImageWindow;

class MainWindow : public QMainWindow{
public:
    MainWindow(QWidget* parent = nullptr);
private:
    std::unique_ptr<QImage> image = nullptr;
    void openImage();
    ImageWindow *image_window;
    static constexpr QSize GraphSize = QSize(200,200);

    std::unique_ptr<QPixmap> red_histogram = nullptr;
    std::unique_ptr<QPixmap> green_histogram = nullptr;
    std::unique_ptr<QPixmap> blue_histogram = nullptr;
    std::unique_ptr<QPixmap> lightness_histogram = nullptr;
};

