#pragma once
#include <QMainWindow>

class ImageWindow : public QWidget {
public:
    ImageWindow(QWidget *parent);
    void setImage(QImage *_image);
protected:
    void paintEvent(QPaintEvent *event) override;
private:
    QImage *image = nullptr;
};


