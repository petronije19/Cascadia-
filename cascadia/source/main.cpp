#include <QApplication>
#include <QString>
#include <QVector>

#include "controller.h"
#include "mainwindow.h"

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);
    Controller   controller;
    // MainWindow w;
    // w.show();
    return a.exec();
}
