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
    setFixedSize(1500, 800);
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
    scene->setSceneRect(0, 0, 1000, 600);

    CustomGraphicsView *view = new CustomGraphicsView(this);
    view->setScene(scene);
    view->resize(600, 400);

    int x = (this->width() - view->width()) / 2;
    int y = (this->height() - view->height()) / 2;
    view->move(x, y);

    hexagonGrid = new HexagonGrid(100, 100, 60);
    hexagonGrid->drawGrid(scene);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setRenderHint(QPainter::Antialiasing);

    view->show();


    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 250, 500);

    CustomGraphicsView *rightSideView = new CustomGraphicsView(this);
    rightSideView->setScene(rightSideScene);
    rightSideView->resize(250, 500);

    x = (this->width() + view->width()) / 2;
    y = (this->height() - rightSideView->height()) / 2;
    rightSideView->move(x, y);

    Hexagon *hexagon = new Hexagon(false, 50);
    for (int i = 0; i < 4; ++i) {
        hexagon->drawHexagonView(i+2, 2, rightSideScene);

    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setRenderHint(QPainter::Antialiasing);

    rightSideView->show();


    QGraphicsScene *leftSideScene = new QGraphicsScene();
    leftSideScene->setSceneRect(0, 0, 120, 550);

    QGraphicsView *leftSideView = new QGraphicsView(this);//prebacila sam na qgraphicsview ne treba nama zoom in/out
    leftSideView->setScene(leftSideScene);
    leftSideView->resize(150, 600);
   // view->setGeometry(0,0, 100, 500);


    x = (this->width() - view->width()) /5;//prekrila sam dugme koje se zove nazad ali stavite da se deli sa /2 i x i y i videcete ga
    y = (this->height() - leftSideView->height()) / 5;
    leftSideView->move(x, y);

    QWidget *container = new QWidget();
    QVBoxLayout *layout = new QVBoxLayout(container);

    //PUTANJA SA QRC NE VALJA NE STO, PRAVI SAM FOLDER, MORA SE ISPRAVITI


    QPushButton *button1 = new QPushButton("Button 1");
    button1->setFixedSize(100, 100);
    QPixmap pixmap(":/images/bear-large.jpg");
    button1->setIcon(QIcon(pixmap));
    button1->setIconSize(QSize(80, 80));
    layout->addWidget(button1);




    QPushButton *button2 = new QPushButton("Button 2");
    button2->setFixedSize(100, 100);
    QPixmap pixmap(":/images/elk-large.jpg");
    button1->setIcon(QIcon(pixmap));
    button1->setIconSize(QSize(80, 80));
    layout->addWidget(button2);



    QPushButton *button3 = new QPushButton("Button 3");
    button3->setFixedSize(100, 100);
    QPixmap pixmap(":/images/fox-large.jpg");
    button1->setIcon(QIcon(pixmap));
    button1->setIconSize(QSize(80, 80));
    layout->addWidget(button3);




    QPushButton *button4 = new QPushButton("Button 4");
    button4->setFixedSize(100, 100);
    QPixmap pixmap(":/images/hawk-large.jpg");
    button1->setIcon(QIcon(pixmap));
    button1->setIconSize(QSize(80, 80));
    layout->addWidget(button4);



    QPushButton *button5 = new QPushButton("Button 5");
    QPixmap pixmap(":/images/salmon-large.jpg");
    button1->setIcon(QIcon(pixmap));
    button1->setIconSize(QSize(80, 80));
    button5->setFixedSize(100, 100);
    layout->addWidget(button5);



    QGraphicsProxyWidget *proxy = leftSideScene->addWidget(container);

    leftSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setRenderHint(QPainter::Antialiasing);

    leftSideView->show();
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
