#include <QApplication>
#include <QMainWindow>
#include <QPushButton>

#include "main_window.h"

int main(int argc, char *argv[]) {
    QApplication a(argc, argv);
    QMainWindow *window = new MainWindow();
    window->resize(1280, 960);
    window->show();
    return QApplication::exec();
}
