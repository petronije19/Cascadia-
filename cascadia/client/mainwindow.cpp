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
    setFixedSize(1600, 800);

    setAttribute(Qt::WA_OpaquePaintEvent);

    backgroundColor = "#b05e27";

    ui->stackedWidget->setStyleSheet("QStackedWidget {"
                                     "background-color: " + backgroundColor + ";"
                                     "}");
}

MainWindow::~MainWindow()
{
    delete ui;
    delete hexagonGrid;
}

void MainWindow::on_btSinglePlayer_clicked()
{
    ui->stackedWidget->setCurrentIndex(1);

    QWidget *gameScreen = ui->stackedWidget->widget(1);

    QHBoxLayout *gameLayout = new QHBoxLayout(gameScreen);
    gameLayout->setSpacing(10);
    gameLayout->setContentsMargins(10, 10, 10, 10);

    QGraphicsView *leftSideView = createLeftSideView();
    QGraphicsView *rightSideView = createRightSideView();

    QGraphicsView *topView = createTopView();
    QGraphicsView *centralView = createCentralView();
    QGraphicsView *bottomView = createBottomView();

    QVBoxLayout *verticalBoxLayout = new QVBoxLayout();
    verticalBoxLayout->setSpacing(10);
    verticalBoxLayout->setContentsMargins(0, 0, 0, 0);

    verticalBoxLayout->addWidget(topView);
    verticalBoxLayout->addWidget(centralView);
    verticalBoxLayout->addWidget(bottomView);

    gameLayout->addWidget(leftSideView);
    gameLayout->addLayout(verticalBoxLayout);
    gameLayout->addWidget(rightSideView);
}

QGraphicsView* MainWindow::createTopView()
{
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 1000, 100);

    QGraphicsView *view = new QGraphicsView(this);
    view->setScene(scene);
    view->setFixedSize(1000, 100);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    view->setStyleSheet("QGraphicsView {"
                        "background-color: " + backgroundColor + ";"
                        "}");

    return view;
}

QGraphicsView* MainWindow::createCentralView()
{
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 2000, 2000);

    CustomGraphicsView *view = new CustomGraphicsView(this);
    view->setScene(scene);
    view->setFixedSize(1000, 500);

    hexagonGrid = new HexagonGrid(100, 100, 60);
    hexagonGrid->drawGrid(scene);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return view;
}

QGraphicsView* MainWindow::createBottomView()
{
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 1000, 100);

    QGraphicsView *view = new QGraphicsView(this);
    view->setScene(scene);
    view->setFixedSize(1000, 100);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    view->setStyleSheet("QGraphicsView {"
                        "background-color: " + backgroundColor + ";"
                        "}");

    return view;
}

QGraphicsView* MainWindow::createLeftSideView()
{
    const int viewWidth = 250;
    const int viewHeight = 600;

    QGraphicsScene *leftSideScene = new QGraphicsScene();
    leftSideScene->setSceneRect(0, 0, viewWidth, viewHeight);

    const int buttonWidth = 101;
    const int buttonHeight = 104;
    const int numButtons = 5;
    const int totalButtonHeight = numButtons * buttonHeight + (numButtons - 1) * 20;
    const int startY = (viewHeight - totalButtonHeight) / 2;

    QStringList animalIcons1 = {":/resources/images/bear-mobile-end-scoring.jpg", ":/resources/images/elk-mobile-end-scoring.jpg",
                                ":/resources/images/fox-mobile-end-scoring.jpg", ":/resources/images/hawk-mobile-end-scoring.jpg",
                                ":/resources/images/salmon-mobile-end-scoring.jpg"};

    QStringList animalIcons2 = {":/resources/images/Bear.jpg", ":/resources/images/Elk.jpg",
                                ":/resources/images/Fox.jpg", ":/resources/images/Hawk.jpg",
                                ":/resources/images/Salmon.jpg"};

    for (int i = 0; i < numButtons; ++i) {
        QPushButton *button = new QPushButton();
        button->setFixedSize(buttonWidth, buttonHeight);
        button->setIcon(QIcon(animalIcons1[i]));
        button->setIconSize(QSize(buttonWidth, buttonHeight));

        QGraphicsProxyWidget *proxy = leftSideScene->addWidget(button);

        proxy->setPos((viewWidth - buttonWidth) / 2, startY + i * (buttonHeight + 20));

        connect(button, &QPushButton::clicked, this, [this, i,animalIcons2]() {
            qDebug() << "Kliknuto dugme sa ikonom:" << animalIcons2[i];
            showEnlargedImage(animalIcons2[i]);
        });
    }

    QGraphicsView *leftSideView = new QGraphicsView(this);
    leftSideView->setScene(leftSideScene);
    leftSideView->setFixedSize(viewWidth, viewHeight);
    leftSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setObjectName("leftSideView");
    leftSideView->setStyleSheet("QGraphicsView {"
                                "background-color: " + backgroundColor + ";"
                                                    "}");

    return leftSideView;
}

QGraphicsView* MainWindow::createRightSideView()
{
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 250, 600);

    QGraphicsView *rightSideView = new QGraphicsView(this);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(250, 600);
    rightSideView->setStyleSheet("QGraphicsView {"
                                 "background-color: " + backgroundColor + ";"
                                                     "}");
    rightSideView->setObjectName("rightSideView");

    for (int i = 0; i < 4; ++i) {
        Hexagon *hexagon = new Hexagon(false, 50);
        hexagon->drawHexagonView(i, rightSideScene);
    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return rightSideView;
}

void MainWindow::showEnlargedImage(const QString &imagePath)
{

    QPixmap pixmap(imagePath);
    if (pixmap.isNull()) {
        qDebug() << "Greška pri učitavanju slike:" << imagePath;
        return;
    }

    QLabel *imageLabel = new QLabel(this);
    imageLabel->setPixmap(pixmap.scaled(440, 436, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);

    QDialog *imageDialog = new QDialog(this);
    imageDialog->setModal(true);

    QFileInfo fileInfo(imagePath);
    QString imageName = fileInfo.baseName(); //izvlacim ime fajla za ime kartice, gore da pise

    imageDialog->setWindowTitle(imageName);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(imageLabel);
    imageDialog->setLayout(layout);

    imageDialog->exec();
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

// void MainWindow::on_pbBackSinglePlayer_clicked(){
//     ui->stackedWidget->setCurrentIndex(0);
// }

void MainWindow::on_pbBackMultiPlayer_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackRules_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::on_pbBackSettings_clicked(){
    ui->stackedWidget->setCurrentIndex(0);
}
