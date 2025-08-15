#include "controller.h"
#include "mainwindow.h"
#include <QApplication>
#include <QString>
#include <QVector>

int main(int argc, char *argv[]) {

  QApplication a(argc, argv);
  Controller controller;
  // MainWindow w;
  // w.show();
  return a.exec();
}
