#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "hexagongrid.h"
#include "customgraphicsview.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(1600, 1200);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete hexagonGrid;
}

void MainWindow::on_btSinglePlayer_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 800, 800); //bila je (0,0,400,400)

    CustomGraphicsView *view = new CustomGraphicsView(this);
    view->setScene(scene);
    view->resize(800, 500);

    int x = (this->width() - view->width()) / 2;
    int y = (this->height() - view->height()) / 2;
    view->move(x, y);

    hexagonGrid = new HexagonGrid(50, 50, 30); // smanjila sam mrezu da vidim da li radi ispravno bilo je (100,100,60)
    hexagonGrid->drawGrid(scene);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setRenderHint(QPainter::Antialiasing);

    view->show();
}


void MainWindow::on_btMultiPlayer_clicked() {
    ui->stackedWidget->setCurrentIndex(2);
}

void MainWindow::on_btRules_clicked(){
    ui->stackedWidget->setCurrentIndex(3);
}

void MainWindow::on_btSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(4);
}

void MainWindow::on_btExit_clicked(){
    close();
}

void MainWindow::on_pbBackSinglePlayer_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackMultiPlayer_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackRules_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}
