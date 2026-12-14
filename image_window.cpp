#include "image_window.h"
#include <QPainter>

ImageWindow::ImageWindow(QWidget *parent) : QWidget(parent) {
}

void ImageWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    if (image != nullptr) {
        painter.drawImage(0,0, *image);
    }
}

void ImageWindow::setImage(QImage *_image) {
    image = _image;
    if (image != nullptr && size() != image->size()) {
        setFixedSize(image->size());
    }
    else if (image == nullptr) {
        setFixedSize(0,0);
    }
    update();
}
