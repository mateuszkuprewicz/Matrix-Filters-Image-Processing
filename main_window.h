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
    static constexpr QSize GraphSize = QSize(250,250);
    static constexpr QStringView LightnesOption = u"Lightness";
    static constexpr QStringView RGBOption = u"RGB";
};

