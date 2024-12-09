#include "board.h"
#include "customgraphicsview.h"
#include "token.h"

Board::Board(QWidget *parent, const QString &col)
    : parentWidget(dynamic_cast<QWidget*>(parent)), backgroundColor(col) {
    centralPositions += {{11, 9}, {12, 9}, {12, 10}};
}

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

    GameGui* gameGui = new GameGui(this);
    gameGui->setupUi();
}

QPushButton *Board::getReplaceDuplicateButton() const{
    return replaceDuplicateButton;
}


QGraphicsView* Board::createTopView()
{
    const int viewWidth = 1000;
    const int viewHeight = 60;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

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
    view->setFixedSize(1000, 600);

    hexagonGrid = new HexagonGrid(30, 30, 60);
    hexagonGrid->drawGrid(scene);
    for(int i = 0; i < 3; i++)
        hexagonGrid->setValidNeighbours(centralPositions[i].first, centralPositions[i].second);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return view;
}

QGraphicsView* Board::createBottomView()
{
    const int viewWidth = 1000;
    const int viewHeight = 60;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    view->setStyleSheet("QGraphicsView {"
                        "background-color: " + backgroundColor + ";"
                                            "}");

    const int buttonWidth = 100;
    const int buttonHeight = 30;
    QPushButton *button = new QPushButton();
    button->setFixedSize(buttonWidth, buttonHeight);
    button->setText("Back");

    const int startX = 10;
    QGraphicsProxyWidget *proxy = scene->addWidget(button);
    proxy->setPos(startX, viewHeight / 3);

    QObject::connect(button, &QPushButton::clicked, parentWidget, [this]() {
        QMessageBox msgBox(parentWidget);
        msgBox.setWindowTitle("Confirmation");
        msgBox.setText("Are you sure you want to go back?");
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);

        msgBox.setStyleSheet(
            "QMessageBox {"
            "   background-color: #f6d57c;"
            "}"
            "QMessageBox QPushButton {"
            "   background-color: #af6726;"
            "   color: white;"
            "   border-radius: 5px;"
            "   padding: 10px 20px;"
            "}"
            "QMessageBox QPushButton:hover {"
            "   background-color: #bf7c3f;"
            "}"
            "QMessageBox QLabel {"
            "   font-size: 16px;"
            "   color: #333333;"
            "}"
            );

        msgBox.button(QMessageBox::Yes)->setText("Yes");
        msgBox.button(QMessageBox::No)->setText("No");

        if (msgBox.exec() == QMessageBox::Yes) {
            QStackedWidget* stackedWidget = parentWidget->findChild<QStackedWidget*>();
            if (stackedWidget) {
                stackedWidget->setCurrentIndex(0);
            } else {
                qDebug() << "QStackedWidget not found!";
            }
        }
    });

    return view;
}

QGraphicsView* Board::createLeftSideView()
{
    const int viewWidth = 150;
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


/* //PRVOBITNI KOD NE DIRAJ
QGraphicsView* Board::createRightSideView()
{
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 350, 600);

    QGraphicsView *rightSideView = new QGraphicsView(parentWidget);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(250, 600);
    rightSideView->setStyleSheet("QGraphicsView {"
                                 "background-color: " + backgroundColor + ";"
                                                     "}");
    rightSideView->setObjectName("rightSideView");

    replaceDuplicateButton = new QPushButton("Replace Duplicate", rightSideView);
    replaceDuplicateButton->setFixedSize(150, 50);
    replaceDuplicateButton->move(70,30);

    QGraphicsProxyWidget *proxyWidget = new QGraphicsProxyWidget();
    proxyWidget->setWidget(replaceDuplicateButton);
    rightSideScene->addItem(proxyWidget);

    //QObject::connect(replaceDuplicateButton, &QPushButton::clicked, this, &Board::replaceDuplicateButtonClicked);

    for (int i = 0; i < 4; ++i) {
        Hexagon *hexagon = new Hexagon(false,50, 0, 0);
        hexagon->setFlag(QGraphicsItem::ItemIsSelectable);


        hexagon->drawHexagonView(i, rightSideScene);
        hexagon->setTransformOriginPoint(hexagon->boundingRect().center());
        hexagon->setRotation(30);

        Token *token = new Token(25,i);
        token->drawToken(i, rightSideScene);

    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    rightSideView->setStyleSheet("QGraphicsView { background-color: " + backgroundColor + "; }");


    return rightSideView;

}
*/

/* DRUGI POKUSAJJ
void Board::onTokenClicked(Token *token) {
    // Ovaj slot se poziva kada korisnik klikne na token
    // Pozivamo metodu changeImage() na tokenu da promenimo sliku
    token->changeImage();
}

QGraphicsView* Board::createRightSideView() {
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 350, 600);

    QGraphicsView *rightSideView = new QGraphicsView(parentWidget);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(250, 600);

    replaceDuplicateButton = new QPushButton("Replace Duplicate", rightSideView);
    replaceDuplicateButton->setFixedSize(150, 50);
    replaceDuplicateButton->move(70, 30);
    QGraphicsProxyWidget *proxyWidget = new QGraphicsProxyWidget();
    proxyWidget->setWidget(replaceDuplicateButton);
    rightSideScene->addItem(proxyWidget);

    for (int i = 0; i < 4; ++i) {
        Hexagon *hexagon = new Hexagon(false, 50, 0, 0);
        hexagon->drawHexagonView(i, rightSideScene);
        Token *token = new Token(25, i, rightSideScene);
        token->drawToken(rightSideScene);

        // Povezivanje signala iz Token-a sa slotom u Board-u
        QObject::connect(token, &Token::tokenClicked, this, &Board::onTokenClicked);
    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return rightSideView;
}
DRUGI POKUSAJ
*/

QGraphicsView* Board::createRightSideView()
{
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 350, 600);

    QGraphicsView *rightSideView = new QGraphicsView(parentWidget);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(250, 600);
    rightSideView->setStyleSheet("QGraphicsView {"
                                 "background-color: " + backgroundColor + ";"
                                                     "}");
    rightSideView->setObjectName("rightSideView");

    replaceDuplicateButton = new QPushButton("Replace Duplicate", rightSideView);
    replaceDuplicateButton->setFixedSize(150, 50);
    replaceDuplicateButton->move(70,30);

    QGraphicsProxyWidget *proxyWidget = new QGraphicsProxyWidget();
    proxyWidget->setWidget(replaceDuplicateButton);
    rightSideScene->addItem(proxyWidget);

    // Kreiranje hexagona i tokena sa slikama
    for (int i = 0; i < 4; ++i) {
        // Kreiranje hexagona
        Hexagon *hexagon = new Hexagon(false,50, 0, 0);
        hexagon->setFlag(QGraphicsItem::ItemIsSelectable);
        hexagon->drawHexagonView(i, rightSideScene);
        hexagon->setTransformOriginPoint(hexagon->boundingRect().center());
        hexagon->setRotation(30);

        // Kreiranje tokena sa slikom
        Token *token = new Token(i); // Kreiramo token sa početnim indeksom
        token->drawToken(i, rightSideScene); // Crtamo token na sceni
    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    rightSideView->setStyleSheet("QGraphicsView { background-color: " + backgroundColor + "; }");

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
    QString imageName = fileInfo.baseName();

    imageDialog->setWindowTitle(imageName);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(imageLabel);
    imageDialog->setLayout(layout);

    imageDialog->exec();

}
