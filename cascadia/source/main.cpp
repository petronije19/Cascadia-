#include <QApplication>
#include <QString>
#include <QVector>

#include "controller.h"
#include "mainwindow.h"

auto main(int argc, char *argv[]) -> int
{
    QApplication a(argc, argv);
    Controller   controller;
    // MainWindow w;
    // w.show();
    return a.exec();
}
