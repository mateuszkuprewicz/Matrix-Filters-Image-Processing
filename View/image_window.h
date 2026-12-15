#pragma once
#include <QMainWindow>
#include <QPoint>

class ImageWindow : public QWidget {
    Q_OBJECT
public:
    ImageWindow(QWidget *parent);
    void setImage(QImage *_image);
    void setShowRegion(bool show);
    void setRegionRadius(int radius);
    void setRegionCenter(const QPoint &center);

    signals:
        void centerChanged(const QPoint &center);

protected:
    void paintEvent(QPaintEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

private:
    QImage *image = nullptr;
    bool show_region = false;
    int region_radius = 0;
    QPoint region_center = QPoint(0, 0);
    bool is_dragging = false;
    QPoint drag_offset = QPoint(0, 0);
};