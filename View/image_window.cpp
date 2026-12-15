#include "image_window.h"
#include <QPainter>
#include <QMouseEvent>
#include <QPen>
#include <algorithm>

ImageWindow::ImageWindow(QWidget *parent) : QWidget(parent) {
}

void ImageWindow::paintEvent(QPaintEvent *event) {
    QPainter painter(this);
    if (image != nullptr) {
        painter.drawImage(0,0, *image);

        if (show_region) {
            QPen pen(Qt::DashLine);
            pen.setColor(Qt::red);
            pen.setWidth(2);
            painter.setPen(pen);
            painter.setBrush(Qt::NoBrush);
            painter.drawEllipse(region_center, region_radius, region_radius);
        }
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

void ImageWindow::setShowRegion(bool show) {
    show_region = show;
    if (!show_region) {
        is_dragging = false;
    }
    update();
}

void ImageWindow::setRegionRadius(int radius) {
    region_radius = radius;
    update();
}

void ImageWindow::setRegionCenter(const QPoint &center) {
    region_center = center;
    update();
}

void ImageWindow::mousePressEvent(QMouseEvent *event) {
    if (show_region && image != nullptr && event->button() == Qt::LeftButton) {
        const QPoint pos = event->pos();
        const QPoint diff = pos - region_center;
        const int distSq = diff.x() * diff.x() + diff.y() * diff.y();
        const int grabRadius = std::max(region_radius, 5);

        if (distSq <= grabRadius * grabRadius) {
            is_dragging = true;
            drag_offset = pos - region_center;
        }
    }
    QWidget::mousePressEvent(event);
}

void ImageWindow::mouseMoveEvent(QMouseEvent *event) {
    if (is_dragging && show_region && image != nullptr) {
        QPoint newCenter = event->pos() - drag_offset;
        newCenter.setX(std::clamp(newCenter.x(), 0, image->width() - 1));
        newCenter.setY(std::clamp(newCenter.y(), 0, image->height() - 1));

        if (newCenter != region_center) {
            region_center = newCenter;
            emit centerChanged(region_center);
            update();
        }
    }
    QWidget::mouseMoveEvent(event);
}

void ImageWindow::mouseReleaseEvent(QMouseEvent *event) {
    if (event->button() == Qt::LeftButton) {
        is_dragging = false;
    }
    QWidget::mouseReleaseEvent(event);
}