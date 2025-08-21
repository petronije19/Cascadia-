#include "controller.h"
#include "mainwindow.h"
#include <qapplication.h>

auto main(int argc, char *argv[]) -> int {

  QApplication a(argc, argv);
  Controller controller;
  // MainWindow w;
  // w.show();
  return a.exec();
}
