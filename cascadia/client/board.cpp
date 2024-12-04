#include "board.h"
#include "customgraphicsview.h"

Board::Board(QWidget *parent, const QString &col)
    : parentWidget(dynamic_cast<QWidget*>(parent)), backgroundColor(col) {}

Board::~Board() {
    delete hexagonGrid;
    for(auto v : views) {
        delete v;
    }
}

void Board::createBoard()
{
    if (!parentWidget) return;

    QWidget *currentWidget = dynamic_cast<QMainWindow *>(parentWidget)
                                 ->findChild<QStackedWidget *>("stackedWidget")
                                 ->widget(1);

    if (!currentWidget) return;

    QHBoxLayout *gameLayout = new QHBoxLayout(currentWidget);
    gameLayout->setSpacing(10);
    gameLayout->setContentsMargins(10, 10, 10, 10);

    QGraphicsView *leftSideView = createLeftSideView();
    QGraphicsView *rightSideView = createRightSideView();
    QGraphicsView *topView = createTopView();
    QGraphicsView *centralView = createCentralView();
    QGraphicsView *bottomView = createBottomView();

    views.append(leftSideView);
    views.append(rightSideView);
    views.append(topView);
    views.append(centralView);
    views.append(bottomView);

    QVBoxLayout *verticalBoxLayout = new QVBoxLayout();
    verticalBoxLayout->setSpacing(10);
    verticalBoxLayout->setContentsMargins(0, 0, 0, 0);

    verticalBoxLayout->addWidget(topView);
    verticalBoxLayout->addWidget(centralView);
    verticalBoxLayout->addWidget(bottomView);

    gameLayout->addWidget(leftSideView);
    gameLayout->addLayout(verticalBoxLayout);
    gameLayout->addWidget(rightSideView);

    currentWidget->setLayout(gameLayout);
}


QGraphicsView* Board::createTopView()
{
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 1000, 100);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(1000, 100);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    view->setStyleSheet("QGraphicsView {"
                        "background-color: " + backgroundColor + ";"
                                            "}");

    return view;

}

QGraphicsView* Board::createCentralView()
{
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 2000, 2000);

    CustomGraphicsView *view = new CustomGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(1000, 500);

    hexagonGrid = new HexagonGrid(30, 30, 60);
    hexagonGrid->drawGrid(scene);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return view;
}

QGraphicsView* Board::createBottomView()
{
    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, 1000, 100);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(1000, 100);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    view->setStyleSheet("QGraphicsView {"
                        "background-color: " + backgroundColor + ";"
                                            "}");

    return view;

}

QGraphicsView* Board::createLeftSideView()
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

        QObject::connect(button, &QPushButton::clicked, parentWidget, [this, i, animalIcons2]() {
            qDebug() << "Kliknuto dugme sa ikonom:" << animalIcons2[i];
            showEnlargedImage(animalIcons2[i]);
        });
    }

    QGraphicsView *leftSideView = new QGraphicsView(parentWidget);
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


QGraphicsView* Board::createRightSideView()
{
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 250, 600);

    QGraphicsView *rightSideView = new QGraphicsView(parentWidget);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(250, 600);
    rightSideView->setStyleSheet("QGraphicsView {"
                                 "background-color: " + backgroundColor + ";"
                                                     "}");
    rightSideView->setObjectName("rightSideView");

    for (int i = 0; i < 4; ++i) {
        Hexagon *hexagon = new Hexagon(false, 50, 0, 0);
        hexagon->drawHexagonView(i, rightSideScene);
    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return rightSideView;

}

void Board::showEnlargedImage(const QString &imagePath)
{
    QPixmap pixmap(imagePath);
    if (pixmap.isNull()) {
        qDebug() << "Greška pri učitavanju slike:" << imagePath;
        return;
    }

    QLabel *imageLabel = new QLabel(parentWidget);
    imageLabel->setPixmap(pixmap.scaled(440, 436, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);

    QDialog *imageDialog = new QDialog(parentWidget);
    imageDialog->setModal(true);

    QFileInfo fileInfo(imagePath);
    QString imageName = fileInfo.baseName(); //izvlacim ime fajla za ime kartice, gore da pise

    imageDialog->setWindowTitle(imageName);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(imageLabel);
    imageDialog->setLayout(layout);

    imageDialog->exec();

}
