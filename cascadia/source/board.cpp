#include "board.h"
#include "customgraphicsview.h"
#include "mainwindow.h"

#include <QListWidget>

// TODO: select za tokene

Board::Board(QWidget *parent, const QString &col, Player *player)
    : parentWidget(dynamic_cast<QWidget*>(parent)), backgroundColor(col), isMultiplayer(false), currentPlayer(player) {
    centralPositions += {{11, 9}, {12, 9}, {12, 10}};
}

Board::~Board() {
    for(auto v : views)
        delete v;
}

void Board::createBoard(int i) {
    if (!parentWidget) return;

    QWidget *currentWidget = dynamic_cast<QMainWindow *>(parentWidget)
                                 ->findChild<QStackedWidget *>("stackedWidget")
                                 ->widget(i);

    if (!currentWidget) return;

    dynamic_cast<MainWindow *>(parentWidget)->setFixedSize(1600, 800);

    QHBoxLayout *gameLayout = new QHBoxLayout(currentWidget);
    gameLayout->setSpacing(2);
    gameLayout->setContentsMargins(0, 0, 0, 0);

    QGraphicsView *leftSideView = createLeftSideView();
    QGraphicsView *rightSideView = createRightSideView();
    QGraphicsView *topView = createTopView();
    QGraphicsView *centralView = createCentralView();
    QGraphicsView *bottomView = createBottomView();
    QGraphicsView *chatView = createChatBox();

    views.append(leftSideView);
    views.append(rightSideView);
    views.append(topView);
    views.append(centralView);
    views.append(bottomView);
    views.append(chatView);

    QVBoxLayout *verticalBoxLayout = new QVBoxLayout();
    verticalBoxLayout->setSpacing(2);
    verticalBoxLayout->setContentsMargins(0, 0, 0, 0);
    verticalBoxLayout->addWidget(topView);
    verticalBoxLayout->addWidget(centralView);
    verticalBoxLayout->addWidget(bottomView);

    QVBoxLayout *verticalBoxLayoutRight = new QVBoxLayout();
    verticalBoxLayoutRight->setSpacing(2);
    verticalBoxLayoutRight->setContentsMargins(0, 0, 0, 0);
    verticalBoxLayoutRight->addWidget(rightSideView);
    verticalBoxLayoutRight->addWidget(chatView);

    gameLayout->addWidget(leftSideView);
    gameLayout->addLayout(verticalBoxLayout);
    gameLayout->addLayout(verticalBoxLayoutRight);

    currentWidget->setLayout(gameLayout);
}

QPushButton *Board::getReplaceDuplicateButton() const {
    return replaceDuplicateButton;
}

QPushButton *Board::getCancelButton() const {
    return cancelButton;
}

QPushButton *Board::getConfirmButton() const {
    return confirmButton;
}

QPushButton *Board::getRotateCounterClockwiseButton() const {
    return rotateCounterClockwiseButton;
}

QPushButton *Board::getRotateClockwiseButton() const {
    return rotateClockwiseButton;
}


QVector<std::pair<int, int> > Board::getCentralPositions() const {
    return centralPositions;
}

QVector<Hexagon *> Board::getCurrentHexagons() const {
    return currentHexagons;
}

bool Board::getIsMultiplayer() const {
    return isMultiplayer;
}

void Board::enableCancelButton() const {
    cancelButton->setEnabled(true);
    cancelButton->setVisible(true);
}

void Board::enableConfirmButton() const {
    confirmButton->setEnabled(true);
    confirmButton->setVisible(true);
}

void Board::enableRotateCounterClockwiseButton() const {
    rotateCounterClockwiseButton->setEnabled(true);
    rotateCounterClockwiseButton->setVisible(true);
}

void Board::enablegetRotateClockwiseButton() const {
    rotateClockwiseButton->setEnabled(true);
    rotateClockwiseButton->setVisible(true);
}

void Board::enableUndoButton() const {
    undoButton->setEnabled(true);
}

void Board::enableTokenButton(int i) const{
    currentTokens[i]->setEnabled(true);
}

void Board::enableReplaceDuplicateButton() const{
    replaceDuplicateButton->setEnabled(true);
}

void Board::enableFreeChoiceButton() const{
    freeChoiceButton->setEnabled(true);
}

void Board::enableReplaceTokensButton() const{
    replaceTokensButton->setEnabled(true);
}

void Board::disableCancelButton() const {
    cancelButton->setEnabled(false);
    cancelButton->setVisible(false);
}

void Board::disableConfirmButton() const {
    confirmButton->setEnabled(false);
    confirmButton->setVisible(false);
}

void Board::disableRotateCounterClockwiseButton() const {
    rotateCounterClockwiseButton->setEnabled(false);
    rotateCounterClockwiseButton->setVisible(false);
}

void Board::disablegetRotateClockwiseButton() const {
    rotateClockwiseButton->setEnabled(false);
    rotateClockwiseButton->setVisible(false);
}

void Board::disableUndoButton() const {
    undoButton->setEnabled(false);
}

void Board::disableTokenButton(int i) const{
    currentTokens[i]->setEnabled(false);
}

void Board::disableReplaceDuplicateButton() const{
    replaceDuplicateButton->setEnabled(false);
}

void Board::disableFreeChoiceButton() const{
    freeChoiceButton->setEnabled(false);
}

void Board::disableReplaceTokensButton() const{
    replaceTokensButton->setEnabled(false);
}

void Board::setIsMultiplayer(bool newIsMultiplayer) {
    isMultiplayer = newIsMultiplayer;
}

void Board::setCurrentPlayer(Player *newCurrentPlayer) {
    currentPlayer = newCurrentPlayer;
}

QLabel *Board::getCurrentPlayerLabel() const {
    return currentPlayerLabel;
}

QPushButton *Board::getUsePineconeButton() const {
    return usePineconeButton;
}

QVector<Token *> Board::getCurrentTokens() const {
    return currentTokens;
}

Player *Board::getCurrentPlayer() const {
    return currentPlayer;
}

QGraphicsScene *Board::getCentralScene() const {
    return centralScene;
}

void Board::updateCurrentPlayerLabel() {
    if (currentPlayerLabel && currentPlayer) {
        currentPlayerLabel->setText(currentPlayer->playerName());
    }
}

QLabel *Board::getTurnsLeftLabel() const {
    return turnsLeftLabel;
}

QLabel *Board::getPineconeText() const {
    return pineconeText;
}

QGraphicsView* Board::createTopView() {
    const int viewWidth = 1150;
    const int viewHeight = 60;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("QGraphicsView {background-color: " + backgroundColor + "; border: none;}");

    QWidget *container = new QWidget(view);
    QHBoxLayout *layout = new QHBoxLayout(container);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(15);

    leftArrowButton = new QPushButton("\u2190");
    undoButton = new QPushButton("Undo");

    currentPlayerLabel = new QLabel(getCurrentPlayer()->playerName());
    currentPlayerLabel->setFixedSize(200, 30);
    currentPlayerLabel->setAlignment(Qt::AlignCenter);
    currentPlayerLabel->setStyleSheet("QLabel { font-weight: bold; color: white; }");

    rulesButton = new QPushButton("Rules");
    rightArrowButton = new QPushButton("\u2192");

    QString buttonStyle = dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle();
    leftArrowButton->setStyleSheet(buttonStyle);
    undoButton->setStyleSheet(buttonStyle);
    rulesButton->setStyleSheet(buttonStyle);
    rightArrowButton->setStyleSheet(buttonStyle);

    QSize elementSize(90, 50);
    leftArrowButton->setFixedSize(elementSize);
    undoButton->setFixedSize(elementSize);
    rulesButton->setFixedSize(elementSize);
    rightArrowButton->setFixedSize(elementSize);

    undoButton->setEnabled(false);

    layout->addStretch();
    layout->addWidget(leftArrowButton);
    layout->addWidget(undoButton);
    layout->addWidget(currentPlayerLabel);
    layout->addWidget(rulesButton);
    layout->addWidget(rightArrowButton);
    layout->addStretch();

    container->setLayout(layout);
    container->setGeometry(0, 0, viewWidth, viewHeight);

    return view;
}

QGraphicsView* Board::createCentralView() {
    centralScene = new QGraphicsScene();
    centralScene->setSceneRect(0, 0, 2000, 2000);

    CustomGraphicsView *view = new CustomGraphicsView(parentWidget);
    view->setScene(centralScene);
    view->setStyleSheet(QString("CustomGraphicsView {border: 4px solid #333333;}"));
    view->setFixedSize(1129, 600);

    //HexagonGrid *hexagonGrid = getCurrentPlayer()->hexagonGrid();
    //hexagonGrid->drawGrid(centralScene);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return view;
}

QGraphicsView* Board::createBottomView() {
    const int viewWidth = 1150;
    const int viewHeight = 60;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    cancelButton = new QPushButton("Cancel", view);
    cancelButton->setFixedSize(150, 50);
    cancelButton->move((view->width() - 7.5*cancelButton->width())/2 ,0);
    cancelButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());
    cancelButton->setEnabled(false);
    cancelButton->setVisible(false);
    scene->addWidget(cancelButton);

    confirmButton = new QPushButton("Confirm", view);
    confirmButton->setFixedSize(150, 50);
    confirmButton->move((view->width() - 5*confirmButton->width())/2 ,0);
    confirmButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());
    confirmButton->setEnabled(false);
    confirmButton->setVisible(false);
    scene->addWidget(confirmButton);

    turnsLeftLabel = new QLabel("Turns left:  19", view);
    turnsLeftLabel->setFixedSize(150, 50);
    turnsLeftLabel->move((view->width() - turnsLeftLabel->width()) / 2 - 50, 0);
    turnsLeftLabel->setStyleSheet("QLabel { font-weight: bold; color: white; }");
    scene->addWidget(turnsLeftLabel);

    rotateCounterClockwiseButton = new QPushButton("Rotate counter - clockwise", view);
    rotateCounterClockwiseButton->setFixedSize(250, 50);
    rotateCounterClockwiseButton->move((view->width() - rotateCounterClockwiseButton->width())/2 +200 ,0);
    rotateCounterClockwiseButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());
    rotateCounterClockwiseButton->setEnabled(false);
    rotateCounterClockwiseButton->setVisible(false);
    scene->addWidget(rotateCounterClockwiseButton);

    rotateClockwiseButton = new QPushButton("Rotate clockwise", view);
    rotateClockwiseButton->setFixedSize(200, 50);
    rotateClockwiseButton->move((view->width() - rotateClockwiseButton->width())/2+450 ,0);
    rotateClockwiseButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());
    rotateClockwiseButton->setEnabled(false);
    rotateClockwiseButton->setVisible(false);
    scene->addWidget(rotateClockwiseButton);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("QGraphicsView {background-color: " + backgroundColor + "; border: none; }");

    return view;
}

QGraphicsView* Board::createLeftSideView() {
    const int viewWidth = 150;
    const int viewHeight = 750;

    QGraphicsScene *leftSideScene = new QGraphicsScene();
    leftSideScene->setSceneRect(0, 0, viewWidth, viewHeight);

    QWidget *pineconeWidget = new QWidget();
    pineconeWidget->setFixedSize(viewWidth, 80);
    pineconeWidget->setStyleSheet("QWidget { background-color: " + backgroundColor + "; }");

    QHBoxLayout *hLayout = new QHBoxLayout(pineconeWidget);
    hLayout->setSpacing(10);

    usePineconeButton = new QPushButton(pineconeWidget);
    usePineconeButton->setFixedSize(65, 65);
    QIcon pineconeIcon;
    pineconeIcon.addPixmap(QPixmap(":/resources/images/pinecone.png"), QIcon::Normal);
    pineconeIcon.addPixmap(QPixmap(":/resources/images/pinecone.png"), QIcon::Disabled);
    usePineconeButton->setIcon(pineconeIcon);
    usePineconeButton->setIconSize(QSize(60, 60));
    usePineconeButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  border-radius: 30px;"
        "  background-color: transparent; }"
        "QPushButton:hover { background-color: rgba(255, 255, 255, 30); }"
        );
    hLayout->addWidget(usePineconeButton);

    pineconeText = new QLabel("0");
    pineconeText->setFixedSize(30, 60);
    pineconeText->setAlignment(Qt::AlignCenter);
    pineconeText->setStyleSheet("QLabel { color: white; font-size: 24px; }");
    hLayout->addWidget(pineconeText);

    QGraphicsWidget *pineconeGraphicsWidget = leftSideScene->addWidget(pineconeWidget);
    pineconeGraphicsWidget->setPos(0, 0);

    freeChoiceButton = new QPushButton("Free Choice");
    freeChoiceButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());
    replaceTokensButton = new QPushButton("Token Exchange");
    replaceTokensButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());

    QObject::connect(usePineconeButton, &QPushButton::clicked, parentWidget, [this]() {
        QDialog* msgBox = new QDialog(parentWidget);
        msgBox->setWindowTitle("Use Pinecone");
        msgBox->setFixedSize(250, 170);
        msgBox->setStyleSheet(
                            "QDialog {"
                            "   background-color: #f6d57c;"
                            "   font-weight: bold;"
                            "}"
                            "QDialog QPushButton {"
                            "   background-color: #af6726;"
                            "   color: white;"
                            "   border-radius: 5px;"
                            "   padding: 10px 20px;"
                            "}"
                            "QDialog QPushButton:hover {"
                            "   background-color: #bf7c3f;"
                            "}"
                            "QDialog QLabel {"
                            "   font-size: 16px;"
                            "   color: #333333;"
                            "}"
                            );

        QVBoxLayout* layout = new QVBoxLayout(msgBox);
        QLabel* label = new QLabel("Choose one option:");
        label->setStyleSheet(
            "QLabel {"
            "   font-weight: bold;"
            "}"
            );
        layout->addWidget(label, 0, Qt::AlignCenter);

        // freeChoiceButton = new QPushButton("Free Choice", msgBox);
        // replaceDuplicateButton = new QPushButton("Token Exchange", msgBox);

        layout->addWidget(freeChoiceButton);
        layout->addWidget(replaceTokensButton);

        msgBox->setLayout(layout);
        msgBox->exec();

        // QMessageBox msgBox(parentWidget);
        // msgBox.setWindowTitle("Msg");
        // msgBox.setText("Please choose how would you like to use the nature token.");
        // freeChoiceButton = msgBox.addButton("Free choice", QMessageBox::ActionRole);
        // replaceTokensButton = msgBox.addButton("Token exchange", QMessageBox::ActionRole);

        // msgBox.setStyleSheet(
        //     "QMessageBox {"
        //     "   background-color: #f6d57c;"
        //     "}"
        //     "QMessageBox QPushButton {"
        //     "   background-color: #af6726;"
        //     "   color: white;"
        //     "   border-radius: 15px;"
        //     "   padding: 20px 20px;"
        //     "}"
        //     "QMessageBox QPushButton:hover {"
        //     "   background-color: #bf7c3f;"
        //     "}"
        //     "QMessageBox QLabel {"
        //     "   font-size: 16px;"
        //     "   color: #333333;"
        //     "}"
        //     );

        // msgBox.exec();

        // if (msgBox.clickedButton() == freeChoiceButton) {
        //     qDebug() << "Free choice.";
        //     //onFreeChoiceClicked();
        // } else if (msgBox.clickedButton() == replaceTokensButton) {
        //     qDebug() << "Token exchange";
        // }
    });

    const int buttonWidth = 101;
    const int buttonHeight = 104;
    const int numButtons = 5;
    const int totalButtonHeight = numButtons * buttonHeight + (numButtons + 1) * 20 + 80;
    const int startY = (viewHeight - totalButtonHeight) / 2;

    QStringList animalIcons1 = {
        ":/resources/images/bear-mobile-end-scoring.jpg",
        ":/resources/images/elk-mobile-end-scoring.jpg",
        ":/resources/images/fox-mobile-end-scoring.jpg",
        ":/resources/images/hawk-mobile-end-scoring.jpg",
        ":/resources/images/salmon-mobile-end-scoring.jpg"
    };

    QStringList animalIcons2 = {
        ":/resources/images/Bear.jpg",
        ":/resources/images/Elk.jpg",
        ":/resources/images/Fox.jpg",
        ":/resources/images/Hawk.jpg",
        ":/resources/images/Salmon.jpg"
    };

    for (int i = 0; i < numButtons; ++i) {
        QPushButton *button = new QPushButton();
        button->setFixedSize(buttonWidth, buttonHeight);
        button->setIcon(QIcon(animalIcons1[i]));
        button->setIconSize(QSize(buttonWidth, buttonHeight));

        QGraphicsWidget *buttonGraphicsWidget = leftSideScene->addWidget(button);
        buttonGraphicsWidget->setPos((viewWidth - buttonWidth) / 2, startY + (i + 1) * (buttonHeight / 2 + 70) - 50);

        QObject::connect(button, &QPushButton::clicked, parentWidget, [this, i, animalIcons2]() {
            qDebug() << "Kliknuto dugme sa ikonom:" << animalIcons2[i];
            showEnlargedImage(animalIcons2[i]);
        });
    }

    QPushButton *backButton = new QPushButton();
    backButton->setFixedSize(101, 40);
    backButton->setText("Back");
    backButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());

    QGraphicsWidget *backButtonGraphicsWidget = leftSideScene->addWidget(backButton);
    backButtonGraphicsWidget->setPos((viewWidth - buttonWidth) / 2, startY + 6 * (buttonHeight / 2 + 70) - 50);

    QObject::connect(backButton, &QPushButton::clicked, parentWidget, [this]() {
        QMessageBox msgBox(parentWidget);
        msgBox.setWindowTitle("Confirmation");
        msgBox.setText("Are you sure you want to go back?");
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);

        msgBox.setStyleSheet(
            "QMessageBox {"
            "   background-color: #f6d57c;"
            "   font-weight: bold;"
            "}"
            "QMessageBox QPushButton {"
            "   background-color: #934e20;"
            "   border: 2px solid #333333;"
            "   color: white;"
            "   font-size: 16px;"
            "   font-weight: bold;"
            "   min-width: 50px;"
            "   min-height: 30px;"
            "}"
            "QMessageBox QPushButton:hover {"
            "   background-color: #bf7c3f;"
            "}"
            "QMessageBox QLabel {"
            "   font-size: 16px;"
            "   color: #333333;"
            "}"
            );

        if (msgBox.exec() == QMessageBox::Yes) {
            QStackedWidget* stackedWidget = parentWidget->findChild<QStackedWidget*>();
            if (stackedWidget) {
                stackedWidget->setCurrentIndex(0);
                QMainWindow *mainWindow = dynamic_cast<QMainWindow*>(parentWidget);
                if (mainWindow) {
                    mainWindow->setFixedSize(800, 600);
                }
            } else {
                qDebug() << "QStackedWidget not found!";
            }
        }
    });

    QGraphicsView *leftSideView = new QGraphicsView(parentWidget);
    leftSideView->setScene(leftSideScene);
    leftSideView->setFixedSize(viewWidth, viewHeight);
    leftSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setObjectName("leftSideView");
    leftSideView->setStyleSheet("QGraphicsView { background-color: " + backgroundColor + "; border: none; }");

    return leftSideView;
}

/*QGraphicsView* Board::createLeftSideView() {

    const int viewWidth = 150;
    const int viewHeight = 750;

    QGraphicsScene *leftSideScene = new QGraphicsScene();
    leftSideScene->setSceneRect(0, 0, viewWidth, viewHeight);

    QWidget *pineconeWidget = new QWidget();
    pineconeWidget->setFixedSize(viewWidth, 80);
    pineconeWidget->setStyleSheet("QWidget { background-color: " + backgroundColor + "; }");

    QHBoxLayout *hLayout = new QHBoxLayout(pineconeWidget);
    hLayout->setSpacing(10);

    usePineconeButton = new QPushButton(pineconeWidget);
    usePineconeButton->setFixedSize(65, 65);
    usePineconeButton->setIcon(QIcon(":/resources/images/pinecone.png"));
    usePineconeButton->setIconSize(QSize(60, 60));
    usePineconeButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  border-radius: 30px;"
        "  background-color: transparent;"
        "}"
        "QPushButton:hover { background-color: rgba(255, 255, 255, 30); }"
        );
    hLayout->addWidget(usePineconeButton);

    pineconeText = new QLabel("0");
    pineconeText->setFixedSize(30, 60);
    pineconeText->setAlignment(Qt::AlignCenter);
    pineconeText->setStyleSheet("QLabel { color: white; font-size: 24px; }");
    hLayout->addWidget(pineconeText);

    QGraphicsWidget *pineconeGraphicsWidget = leftSideScene->addWidget(pineconeWidget);
    pineconeGraphicsWidget->setPos(0, 0);

    const int buttonWidth = 101;
    const int buttonHeight = 104;
    const int numButtons = 5;
    const int totalButtonHeight = numButtons * buttonHeight + (numButtons + 1) * 20 + 80;
    const int startY = (viewHeight - totalButtonHeight) / 2;

    QStringList animalIcons1 = {
        ":/resources/images/bear-mobile-end-scoring.jpg",
        ":/resources/images/elk-mobile-end-scoring.jpg",
        ":/resources/images/fox-mobile-end-scoring.jpg",
        ":/resources/images/hawk-mobile-end-scoring.jpg",
        ":/resources/images/salmon-mobile-end-scoring.jpg"
    };

    QStringList animalIcons2 = {
        ":/resources/images/Bear.jpg",
        ":/resources/images/Elk.jpg",
        ":/resources/images/Fox.jpg",
        ":/resources/images/Hawk.jpg",
        ":/resources/images/Salmon.jpg"
    };

    for (int i = 0; i < numButtons; ++i) {
        QPushButton *button = new QPushButton();
        button->setFixedSize(buttonWidth, buttonHeight);
        button->setIcon(QIcon(animalIcons1[i]));
        button->setIconSize(QSize(buttonWidth, buttonHeight));

        QGraphicsWidget *buttonGraphicsWidget = leftSideScene->addWidget(button);
        buttonGraphicsWidget->setPos((viewWidth - buttonWidth) / 2, startY + (i + 1) * (buttonHeight / 2 + 70) - 50);

        QObject::connect(button, &QPushButton::clicked, parentWidget, [this, i, animalIcons2]() {
            qDebug() << "Kliknuto dugme sa ikonom:" << animalIcons2[i];
            showEnlargedImage(animalIcons2[i]);
        });
    }

    QPushButton *backButton = new QPushButton();
    backButton->setFixedSize(101, 40);
    backButton->setText("Back");
    backButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());

    QGraphicsWidget *backButtonGraphicsWidget = leftSideScene->addWidget(backButton);
    backButtonGraphicsWidget->setPos((viewWidth - buttonWidth) / 2, startY + 6 * (buttonHeight / 2 + 70) - 50);

    QObject::connect(backButton, &QPushButton::clicked, parentWidget, [this]() {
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
                QMainWindow *mainWindow = dynamic_cast<QMainWindow*>(parentWidget);
                if (mainWindow) {
                    mainWindow->setFixedSize(800, 600);
                }
            } else {
                qDebug() << "QStackedWidget not found!";
            }
        }
    });

    QGraphicsView *leftSideView = new QGraphicsView(parentWidget);
    leftSideView->setScene(leftSideScene);
    leftSideView->setFixedSize(viewWidth, viewHeight);
    leftSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setObjectName("leftSideView");
    leftSideView->setStyleSheet("QGraphicsView { background-color: " + backgroundColor + "; border: none; }");

    return leftSideView;
}*/

QGraphicsView* Board::createRightSideView() {
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setSceneRect(0, 0, 230, 560);

    QGraphicsView *rightSideView = new QGraphicsView(parentWidget);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(230, 560);
    rightSideView->setObjectName("rightSideView");

    replaceDuplicateButton = new QPushButton("Replace Duplicate", rightSideView);
    replaceDuplicateButton->setFixedSize(170, 50);
    replaceDuplicateButton->move((rightSideView->width() - replaceDuplicateButton->width()) / 2, 15);
    replaceDuplicateButton->setStyleSheet(dynamic_cast<MainWindow*>(parentWidget)->getButtonStyle());
    replaceDuplicateButton->setEnabled(false);
    rightSideScene->addWidget(replaceDuplicateButton);

    for (int i = 0; i < 4; ++i) {
        Hexagon *hexagon = new Hexagon(false, 50, 0, 0);
        hexagon->drawHexagonView(i, rightSideScene);
        currentHexagons.append(hexagon);

        Token *token = new Token(i);

        float xOffset = rightSideScene->width() / 2 - 70;
        float yOffset = rightSideScene->height() / 5.2 * i + rightSideScene->height() / 4;

        token->setPos(xOffset, yOffset);
        token->setEnabled(false);
        rightSideScene->addItem(token);
        currentTokens.append(token);
    }

    rightSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    rightSideView->setStyleSheet("QGraphicsView {background-color: " + backgroundColor + "; border: none }");

    return rightSideView;
}

QGraphicsView* Board::createChatBox() {

    const int viewWidth = 230;
    const int viewHeight = 180;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("QGraphicsView {border: none;}");

    if(getIsMultiplayer()) {

        view->setStyleSheet("QGraphicsView {background-color: " + backgroundColor + "; border: 3px solid #333333; }");

        QColor bgColor(backgroundColor);
        QColor inputColor = bgColor.lighter(140);
        QColor chatBoxColor = bgColor.lighter(120);

        messageInput = new QLineEdit();
        messageInput->setFixedSize(viewWidth, 20);
        messageInput->setStyleSheet("QLineEdit { background-color: " + inputColor.name() + "; border: 1px solid #333333;" +
                                    "color: black; }");

        chatBox = new QListWidget();
        chatBox->setFixedSize(viewWidth, viewHeight - messageInput->height());
        chatBox->setStyleSheet("QListWidget { background-color: " + chatBoxColor.name() + "; color: black; }");

        scene->addWidget(messageInput)->setPos(0, chatBox->height());
        scene->addWidget(chatBox)->setPos(0, 0);

        connect(messageInput, &QLineEdit::returnPressed, this, [this]() {
            QString text = messageInput->text();
            if (!text.isEmpty()) {
                emit messageEntered(text);
                messageInput->clear();
                // TODO: dodati username
                chatBox->addItem(text);
            }
        });
    }

    return view;
}

void Board::lock() {
    // Gasenjem plocica se "gase" i dugmici ispod mreze
    // jer se oni ne pojavljuju dok se ne postavi plocica pa ne mogu ni biti kliknuti
    for(auto& h : currentHexagons)
        h->setEnabled(false);
    for(auto& t : currentTokens)
        t->setEnabled(false);
    usePineconeButton->setEnabled(false);
    undoButton->setEnabled(false);
    replaceDuplicateButton->setEnabled(false);
}

void Board::unlock() {
    for(auto& h : currentHexagons)
        h->setEnabled(true);
    for(auto& t : currentTokens)
        t->setEnabled(true);
    usePineconeButton->setEnabled(true);
    undoButton->setEnabled(true);
    replaceDuplicateButton->setEnabled(true);
}

void Board::on_messageReceived(const QString &username, const QString &message) {
    if (chatBox) {
        chatBox->addItem(username + ": " + message);
    } else {
        qDebug() << "Error: chatBox is not initialized!";
    }
}

void Board::showEnlargedImage(const QString &imagePath) {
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

QPushButton* Board::getLeftArrowButton() const {
    return leftArrowButton;
}

QPushButton* Board::getUndoButton() const {
    return undoButton;
}

QPushButton* Board::getRulesButton() const {
    return rulesButton;
}

QPushButton* Board::getRightArrowButton() const {
    return rightArrowButton;
}


QPushButton *Board::getFreeChoiceButton() const {
    return freeChoiceButton;
}

QPushButton *Board::getReplaceTokensButton() const {
    return replaceTokensButton;
}
