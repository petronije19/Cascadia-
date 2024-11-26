#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "hexagongrid.h"
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CascadiaGame)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);

    // Kreiranje HexagonGrid widget-a
    int rows = 10;
    int cols = 10;
    float hexagonSize = 30.0f;

    hexagonGrid = new HexagonGrid(rows, cols, hexagonSize, this);
    ui->stackedWidget->addWidget(hexagonGrid);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete hexagonGrid;
}

void MainWindow::on_btSinglePlayer_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);
    ui->stackedWidget->setCurrentWidget(hexagonGrid);

    // error: not contained in stack
    // QVBoxLayout *layout = qobject_cast<QVBoxLayout*>(ui->hexagonWidget->layout());
    // if (layout) {
    //     layout->addWidget(hexagonGrid);
    // }
    // ui->stackedWidget->setCurrentWidget(ui->hexagonWidget);

    // errror: 'vlGrid' undeclared identifier
    // ui->vlGrid->addWidget(hexagonGrid);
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
