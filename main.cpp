#include <QApplication>
#include <QMainWindow>
#include <QPushButton>

#include "View/main_window.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QMainWindow *window = new MainWindow();
    window->resize(1280, 700);
    window->show();
    qDebug() << "Min size:" << window->minimumSizeHint();
    return QApplication::exec();
}