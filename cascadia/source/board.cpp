#include "board.h"

#include <QGraphicsOpacityEffect>
#include <QListWidget>
#include <QTimer>

#include "customgraphicsview.h"
#include "mainwindow.h"

Board::Board(QWidget *parent, const QString &col, Player *player)
    : parentWidget(dynamic_cast<QWidget *>(parent)), backgroundColor(col), isMultiplayer(false),
      currentPlayer(player)
{
    centralPositions += {{11, 9}, {12, 9}, {12, 10}};
    grid = new HexagonGrid(30, 30, 60);
}

Board::~Board()
{
    qDeleteAll(views);
    views.clear();
    delete grid;
    grid = nullptr;
}

void Board::createBoard(int i)
{
    if (!parentWidget)
        return;

    QWidget *currentWidget = dynamic_cast<QMainWindow *>(parentWidget)
                                 ->findChild<QStackedWidget *>("stackedWidget")
                                 ->widget(i);

    if (!currentWidget)
        return;

    dynamic_cast<MainWindow *>(parentWidget)->setFixedSize(1600, 800);

    QHBoxLayout *gameLayout = new QHBoxLayout(currentWidget);
    gameLayout->setSpacing(2);
    gameLayout->setContentsMargins(0, 0, 0, 0);

    QGraphicsView *leftSideView  = createLeftSideView();
    QGraphicsView *rightSideView = createRightSideView();
    QGraphicsView *topView       = createTopView();
    QGraphicsView *centralView   = createCentralView();
    QGraphicsView *bottomView    = createBottomView();
    QGraphicsView *chatView      = createChatBox();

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

QPushButton *Board::getReplaceDuplicateButton() const
{
    return replaceDuplicateButton;
}

QPushButton *Board::getCancelButton() const
{
    return cancelButton;
}

QPushButton *Board::getConfirmButton() const
{
    return confirmButton;
}

QPushButton *Board::getRotateCounterClockwiseButton() const
{
    return rotateCounterClockwiseButton;
}

QPushButton *Board::getRotateClockwiseButton() const
{
    return rotateClockwiseButton;
}

QVector<std::pair<int, int>> Board::getCentralPositions() const
{
    return centralPositions;
}

QVector<Hexagon *> Board::getCurrentHexagons() const
{
    return currentHexagons;
}

bool Board::getIsMultiplayer() const
{
    return isMultiplayer;
}

void Board::enableCancelButton() const
{
    cancelButton->setEnabled(true);
    cancelButton->setVisible(true);
}

void Board::enableConfirmButton() const
{
    confirmButton->setEnabled(true);
    confirmButton->setVisible(true);
}

void Board::enableRotateCounterClockwiseButton() const
{
    rotateCounterClockwiseButton->setEnabled(true);
    rotateCounterClockwiseButton->setVisible(true);
}

void Board::enablegetRotateClockwiseButton() const
{
    rotateClockwiseButton->setEnabled(true);
    rotateClockwiseButton->setVisible(true);
}

void Board::enableUndoButton() const
{
    undoButton->setEnabled(true);
}

void Board::enableTokenButton(int i) const
{
    currentTokens[i]->setEnabled(true);
}

void Board::enableReplaceDuplicateButton() const
{
    replaceDuplicateButton->setEnabled(true);
}

void Board::enablePineconeButton() const
{
    usePineconeButton->setEnabled(true);
}

void Board::enableScoreButton() const
{
    QString buttonStyle = dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle();
    scoreButton->setStyleSheet(buttonStyle);

    scoreButton->setEnabled(true);
}

void Board::enableFreeChoiceButton() const
{
    freeChoiceButton->setEnabled(true);
}

void Board::enableReplaceTokensButton() const
{
    replaceTokensButton->setEnabled(true);
}

void Board::enableForceEndTurn() const
{
    forceEndTurn->setEnabled(true);
}

void Board::disableCancelButton() const
{
    cancelButton->setEnabled(false);
    cancelButton->setVisible(false);
}

void Board::disableConfirmButton() const
{
    confirmButton->setEnabled(false);
    confirmButton->setVisible(false);
}

void Board::disableRotateCounterClockwiseButton() const
{
    rotateCounterClockwiseButton->setEnabled(false);
    rotateCounterClockwiseButton->setVisible(false);
}

void Board::disablegetRotateClockwiseButton() const
{
    rotateClockwiseButton->setEnabled(false);
    rotateClockwiseButton->setVisible(false);
}

void Board::disableUndoButton() const
{
    undoButton->setEnabled(false);
}

void Board::disableTokenButton(int i) const
{
    currentTokens[i]->setEnabled(false);
}

void Board::disableReplaceDuplicateButton() const
{
    replaceDuplicateButton->setEnabled(false);
}

void Board::disablePineconeButton() const
{
    usePineconeButton->setEnabled(false);
}

void Board::disableFreeChoiceButton() const
{
    freeChoiceButton->setEnabled(false);
}

void Board::disableReplaceTokensButton() const
{
    replaceTokensButton->setEnabled(false);
}

void Board::disableForceEndTurn() const
{
    forceEndTurn->setEnabled(false);
}

void Board::setIsMultiplayer(bool newIsMultiplayer)
{
    isMultiplayer = newIsMultiplayer;
}

void Board::setCurrentPlayer(Player *newCurrentPlayer)
{
    currentPlayer = newCurrentPlayer;
    currentPlayerLabel->setText(newCurrentPlayer->playerName());
}

QLabel *Board::getCurrentPlayerLabel() const
{
    return currentPlayerLabel;
}

QPushButton *Board::getUsePineconeButton() const
{
    return usePineconeButton;
}

QVector<Token *> Board::getCurrentTokens() const
{
    return currentTokens;
}

Player *Board::getCurrentPlayer() const
{
    return currentPlayer;
}

QGraphicsScene *Board::getCentralScene() const
{
    return centralScene;
}

void Board::updateCurrentPlayerLabel()
{
    if (currentPlayerLabel)
        currentPlayerLabel->setText(currentPlayer->playerName());
}

QLabel *Board::getTurnsLeftLabel() const
{
    return turnsLeftLabel;
}

QLabel *Board::getPineconeText() const
{
    return pineconeText;
}

QGraphicsView *Board::createTopView()
{
    const int viewWidth  = 1150;
    const int viewHeight = 60;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setParent(this);
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("QGraphicsView {background-color: " + backgroundColor + "; border: none;}");

    QWidget     *container = new QWidget(view);
    QHBoxLayout *layout    = new QHBoxLayout(container);

    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(15);

    scoreButton = new QPushButton("Results");

    leftArrowButton = new QPushButton("\u2190");
    undoButton      = new QPushButton("Undo");

    /* qDebug() << (this->getCurrentPlayer()
                     ? "Player: " + this->getCurrentPlayer()->playerName()
                     : "Player is nullptr");*/

    currentPlayerLabel = new QLabel(getCurrentPlayer()->playerName());
    currentPlayerLabel->setFixedSize(200, 30);
    currentPlayerLabel->setAlignment(Qt::AlignCenter);
    currentPlayerLabel->setStyleSheet("QLabel { font: 18px; font-weight: bold; color: white; }");

    rulesButton      = new QPushButton("Rules");
    rightArrowButton = new QPushButton("\u2192");
    forceEndTurn     = new QPushButton("Force End Turn");

    QString buttonStyle = dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle();
    scoreButton->setStyleSheet(buttonStyle);
    leftArrowButton->setStyleSheet(buttonStyle);
    undoButton->setStyleSheet(buttonStyle);
    rulesButton->setStyleSheet(buttonStyle);
    rightArrowButton->setStyleSheet(buttonStyle);
    forceEndTurn->setStyleSheet(buttonStyle);

    QSize elementSize(90, 50);

    scoreButton->setFixedSize(elementSize);
    scoreButton->setEnabled(false);
    scoreButton->setStyleSheet("border: none; background-color: transparent; color: transparent;");
    leftArrowButton->setFixedSize(elementSize);
    undoButton->setFixedSize(elementSize);
    rulesButton->setFixedSize(elementSize);
    rightArrowButton->setFixedSize(elementSize);
    forceEndTurn->setFixedSize(200, 50);

    undoButton->setEnabled(false);
    forceEndTurn->setEnabled(false);

    QSpacerItem *smallSpacer = new QSpacerItem(78, 50, QSizePolicy::Fixed, QSizePolicy::Minimum);

    layout->addWidget(scoreButton);
    layout->addItem(smallSpacer);
    layout->addWidget(leftArrowButton);
    layout->addWidget(undoButton);
    layout->addWidget(currentPlayerLabel);
    layout->addWidget(rulesButton);
    layout->addWidget(rightArrowButton);
    layout->addWidget(forceEndTurn);

    container->setLayout(layout);
    container->setGeometry(0, 0, viewWidth, viewHeight);

    return view;
}

QGraphicsView *Board::createCentralView()
{
    centralScene = new QGraphicsScene();
    centralScene->setParent(this);
    centralScene->setSceneRect(0, 0, 2000, 2000);

    CustomGraphicsView *view = new CustomGraphicsView(parentWidget);
    view->setScene(centralScene);
    view->setStyleSheet(QString("CustomGraphicsView {border: 4px solid #333333;}"));
    view->setFixedSize(1129, 600);

    grid->drawGrid(centralScene);

    container           = new QWidget(view);
    QVBoxLayout *layout = new QVBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    int labelWidth  = 200;
    int labelHeight = 150;

    turnLabel = new QLabel("Your turn!", view);
    turnLabel->setAlignment(Qt::AlignCenter);
    ;
    turnLabel->setFixedSize(labelWidth, labelHeight);
    turnLabel->setStyleSheet("background-color: rgba(0, 0, 0, 150); color: "
                             "white; font-size: 18px; border-radius: 0px;");
    turnLabel->show();

    QGraphicsOpacityEffect *opacityEffect = new QGraphicsOpacityEffect();
    opacityEffect->setOpacity(0.8);
    layout->addWidget(turnLabel);
    container->setLayout(layout);
    container->setGraphicsEffect(opacityEffect);
    int containerX = (view->width() - turnLabel->width()) / 2;
    int containerY = 40;
    container->setGeometry(containerX, containerY, labelWidth, labelHeight);
    container->hide();

    flashAnimation = new QPropertyAnimation(opacityEffect, "opacity");
    flashAnimation->setParent(this);
    flashAnimation->setDuration(400);
    flashAnimation->setStartValue(1.0);
    flashAnimation->setEndValue(0.3);
    flashAnimation->setEasingCurve(QEasingCurve::InOutQuad);
    flashAnimation->setLoopCount(4);
    QObject::connect(flashAnimation, &QPropertyAnimation::finished, this,
                     [this]() { container->hide(); });

    gifLabel      = new QLabel();
    QMovie *movie = new QMovie("://resources/icons and sound/timer.gif", QByteArray(), this);
    movie->setScaledSize(QSize(40, 40));
    gifLabel->setMovie(movie);
    gifLabel->setFixedSize(40, 40);
    gifLabel->setStyleSheet("background: transparent");
    layout->addWidget(gifLabel, 0, Qt::AlignCenter);
    movie->start();

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    return view;
}

QGraphicsView *Board::createBottomView()
{
    const int viewWidth  = 1150;
    const int viewHeight = 60;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setParent(this);
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    cancelButton = new QPushButton("Cancel");
    cancelButton->setFixedSize(150, 50);
    cancelButton->move((view->width() - 7.5 * cancelButton->width()) / 2, 0);
    cancelButton->setStyleSheet(dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());
    cancelButton->setEnabled(false);
    cancelButton->setVisible(false);
    scene->addWidget(cancelButton);

    confirmButton = new QPushButton("Confirm");
    confirmButton->setFixedSize(150, 50);
    confirmButton->move((view->width() - 5 * confirmButton->width()) / 2, 0);
    confirmButton->setStyleSheet(dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());
    confirmButton->setEnabled(false);
    confirmButton->setVisible(false);
    scene->addWidget(confirmButton);

    turnsLeftLabel = new QLabel("Turns left:  19");
    turnsLeftLabel->setFixedSize(150, 50);
    turnsLeftLabel->move((view->width() - turnsLeftLabel->width()) / 2 - 50, 0);
    turnsLeftLabel->setStyleSheet("QLabel { font: 18px; font-weight: bold; "
                                  "color: white; background-color: #b05e27; }");
    scene->addWidget(turnsLeftLabel);

    rotateCounterClockwiseButton = new QPushButton("Rotate counter - clockwise");
    rotateCounterClockwiseButton->setFixedSize(250, 50);
    rotateCounterClockwiseButton->move(
        (view->width() - rotateCounterClockwiseButton->width()) / 2 + 200, 0);
    rotateCounterClockwiseButton->setStyleSheet(
        dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());
    rotateCounterClockwiseButton->setEnabled(false);
    rotateCounterClockwiseButton->setVisible(false);
    scene->addWidget(rotateCounterClockwiseButton);

    rotateClockwiseButton = new QPushButton("Rotate clockwise");
    rotateClockwiseButton->setFixedSize(200, 50);
    rotateClockwiseButton->move((view->width() - rotateClockwiseButton->width()) / 2 + 450, 0);
    rotateClockwiseButton->setStyleSheet(
        dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());
    rotateClockwiseButton->setEnabled(false);
    rotateClockwiseButton->setVisible(false);
    scene->addWidget(rotateClockwiseButton);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("QGraphicsView {background-color: " + backgroundColor +
                        "; border: none; }");
    return view;
}

QGraphicsView *Board::createLeftSideView()
{
    const int viewWidth  = 150;
    const int viewHeight = 750;

    QGraphicsScene *leftSideScene = new QGraphicsScene();
    leftSideScene->setParent(this);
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
    usePineconeButton->setEnabled(false);
    usePineconeButton->setIcon(pineconeIcon);
    usePineconeButton->setIconSize(QSize(60, 60));
    usePineconeButton->setStyleSheet(
        "QPushButton {"
        "  border: none;"
        "  border-radius: 30px;"
        "  background-color: transparent; }"
        "QPushButton:hover { background-color: rgba(255, 255, 255, 30); }");
    hLayout->addWidget(usePineconeButton);

    pineconeText = new QLabel("0");
    pineconeText->setFixedSize(30, 60);
    pineconeText->setAlignment(Qt::AlignCenter);
    pineconeText->setStyleSheet("QLabel { color: white; font-size: 24px; font-weight: bold;}");
    hLayout->addWidget(pineconeText);

    QGraphicsWidget *pineconeGraphicsWidget = leftSideScene->addWidget(pineconeWidget);
    pineconeGraphicsWidget->setPos(0, 0);

    freeChoiceButton = new QPushButton("Free Token Choice");
    freeChoiceButton->setStyleSheet(dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());
    replaceTokensButton = new QPushButton("Token Exchange");
    replaceTokensButton->setStyleSheet(dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());

    QObject::connect(usePineconeButton, &QPushButton::clicked, parentWidget,
                     [this]()
                     {
                         pineconeDialog = new QDialog(parentWidget);
                         pineconeDialog->setWindowTitle("Use Pinecone");
                         pineconeDialog->setFixedSize(250, 170);
                         pineconeDialog->setStyleSheet("QDialog {"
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
                                                       "}");

                         QVBoxLayout *layout = new QVBoxLayout(pineconeDialog);
                         QLabel      *label  = new QLabel("Choose one option:");
                         label->setStyleSheet("QLabel {"
                                              "   font-weight: bold;"
                                              "}");

                         layout->addWidget(label, 0, Qt::AlignCenter);

                         layout->addWidget(freeChoiceButton);
                         layout->addWidget(replaceTokensButton);

                         pineconeDialog->setLayout(layout);
                         pineconeDialog->exec();
                     });

    const int buttonWidth       = 101;
    const int buttonHeight      = 104;
    const int numButtons        = 5;
    const int totalButtonHeight = numButtons * buttonHeight + (numButtons + 1) * 20 + 80;
    const int startY            = (viewHeight - totalButtonHeight) / 2;

    QStringList animalIcons1 = {":/resources/images/bear-mobile-end-scoring.jpg",
                                ":/resources/images/elk-mobile-end-scoring.jpg",
                                ":/resources/images/fox-mobile-end-scoring.jpg",
                                ":/resources/images/hawk-mobile-end-scoring.jpg",
                                ":/resources/images/salmon-mobile-end-scoring.jpg"};

    QStringList animalIcons2 = {":/resources/images/Bear.jpg", ":/resources/images/Elk.jpg",
                                ":/resources/images/Fox.jpg", ":/resources/images/Hawk.jpg",
                                ":/resources/images/Salmon.jpg"};

    for (int i = 0; i < numButtons; ++i)
    {
        QPushButton *button = new QPushButton();
        button->setFixedSize(buttonWidth, buttonHeight);
        button->setIcon(QIcon(animalIcons1[i]));
        button->setIconSize(QSize(buttonWidth, buttonHeight));

        QGraphicsWidget *buttonGraphicsWidget = leftSideScene->addWidget(button);
        buttonGraphicsWidget->setPos((viewWidth - buttonWidth) / 2,
                                     startY + (i + 1) * (buttonHeight / 2 + 70) - 50);

        QObject::connect(button, &QPushButton::clicked, parentWidget,
                         [this, i, animalIcons2]() { showEnlargedImage(animalIcons2[i]); });
    }

    QPushButton *backButton = new QPushButton();
    backButton->setFixedSize(101, 40);
    backButton->setText("Back");
    backButton->setStyleSheet(dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());

    QGraphicsWidget *backButtonGraphicsWidget = leftSideScene->addWidget(backButton);
    backButtonGraphicsWidget->setPos((viewWidth - buttonWidth) / 2,
                                     startY + 6 * (buttonHeight / 2 + 70) - 50);

    QObject::connect(backButton, &QPushButton::clicked, parentWidget,
                     [this]()
                     {
                         QMessageBox msgBox(parentWidget);
                         msgBox.setWindowTitle("Confirmation");
                         msgBox.setText("Are you sure you want to exit the game?");
                         msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
                         msgBox.setStyleSheet("QMessageBox {"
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
                                              "}");

                         if (msgBox.exec() == QMessageBox::Yes)
                         {
                             QStackedWidget *stackedWidget =
                                 parentWidget->findChild<QStackedWidget *>();
                             if (stackedWidget)
                             {
                                 stackedWidget->setCurrentIndex(0);
                                 QMainWindow *mainWindow =
                                     dynamic_cast<QMainWindow *>(parentWidget);
                                 if (mainWindow)
                                 {
                                     mainWindow->setFixedSize(800, 600);
                                 }
                             }
                             else
                             {
                                 // qDebug() << "QStackedWidget not found!";
                             }
                         }
                     });

    QGraphicsView *leftSideView = new QGraphicsView(parentWidget);
    leftSideView->setScene(leftSideScene);
    leftSideView->setFixedSize(viewWidth, viewHeight);
    leftSideView->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    leftSideView->setObjectName("leftSideView");
    leftSideView->setStyleSheet("QGraphicsView { background-color: " + backgroundColor +
                                "; border: none; }");

    return leftSideView;
}

QGraphicsView *Board::createRightSideView()
{
    QGraphicsScene *rightSideScene = new QGraphicsScene();
    rightSideScene->setParent(this);
    rightSideScene->setSceneRect(0, 0, 230, 560);

    QGraphicsView *rightSideView = new QGraphicsView(parentWidget);
    rightSideView->setScene(rightSideScene);
    rightSideView->setFixedSize(230, 560);
    rightSideView->setObjectName("rightSideView");

    replaceDuplicateButton = new QPushButton("Replace Duplicate");
    replaceDuplicateButton->setFixedSize(170, 50);
    replaceDuplicateButton->move((rightSideView->width() - replaceDuplicateButton->width()) / 2,
                                 15);
    replaceDuplicateButton->setStyleSheet(
        dynamic_cast<MainWindow *>(parentWidget)->getButtonStyle());
    replaceDuplicateButton->setEnabled(false);
    rightSideScene->addWidget(replaceDuplicateButton);

    for (int i = 0; i < 4; ++i)
    {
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
    rightSideView->setStyleSheet("QGraphicsView {background-color: " + backgroundColor +
                                 "; border: none }");

    return rightSideView;
}

QGraphicsView *Board::createChatBox()
{
    const int viewWidth  = 230;
    const int viewHeight = 180;

    QGraphicsScene *scene = new QGraphicsScene();
    scene->setParent(this);
    scene->setSceneRect(0, 0, viewWidth, viewHeight);

    QGraphicsView *view = new QGraphicsView(parentWidget);
    view->setScene(scene);
    view->setFixedSize(viewWidth, viewHeight);

    view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    view->setStyleSheet("QGraphicsView {border: none;}");

    if (getIsMultiplayer())
    {
        view->setStyleSheet("QGraphicsView {background-color: " + backgroundColor +
                            "; border: 3px solid #333333; }");

        QColor bgColor(backgroundColor);
        QColor inputColor   = bgColor.lighter(140);
        QColor chatBoxColor = bgColor.lighter(120);

        messageInput = new QLineEdit();
        messageInput->setFixedSize(viewWidth, 20);
        messageInput->setStyleSheet("QLineEdit { background-color: " + inputColor.name() +
                                    "; border: 1px solid #333333;" + "color: black; }");

        chatBox = new QListWidget();
        chatBox->setFixedSize(viewWidth, viewHeight - messageInput->height());
        chatBox->setStyleSheet("QListWidget { background-color: " + chatBoxColor.name() +
                               "; color: black; }");

        scene->addWidget(messageInput)->setPos(0, chatBox->height());
        scene->addWidget(chatBox)->setPos(0, 0);

        connect(messageInput, &QLineEdit::returnPressed, this,
                [this]()
                {
                    QString text = messageInput->text();
                    if (!text.isEmpty())
                    {
                        emit messageEntered(text);
                        messageInput->clear();
                        // chatBox->addItem(this->currentPlayerLabel->text() + ": " + text);
                        chatBox->addItem(this->currentPlayer->playerName() + ": " + text);
                    }
                });
    }

    return view;
}

void Board::on_messageReceived(const QString &username, const QString &message)
{
    if (chatBox)
    {
        // ispisati samo ako je poruka tipa "message"
        chatBox->addItem(username + ": " + message);
    }

    else
    {
        // qDebug() << "Error: chatBox is not initialized!";
    }
}

void Board::on_turnStart()
{
    if (!container || !turnLabel || !flashAnimation)
        return;

    turnLabel->show();
    container->show();

    flashAnimation->start();
}

HexagonGrid *Board::getGrid() const
{
    return grid;
}

QWidget *Board::getParentWidget() const
{
    return parentWidget;
}

void Board::showGrid(HexagonGrid *newGrid)
{
    for (int i = 0; i < grid->getRows(); i++)
        for (int j = 0; j < grid->getCols(); j++)
            grid->getTiles()[i][j]->setTileData(*newGrid->getTiles()[i][j]->getTileData());
    grid->drawSelectableTiles();
}

void Board::setCurrentHexagons(const QVector<Hexagon *> &newCurrentHexagons)
{
    currentHexagons = newCurrentHexagons;
}

void Board::setCurrentTokens(const QVector<Token *> &newCurrentTokens)
{
    currentTokens = newCurrentTokens;
}

void Board::lock()
{
    for (auto &h : currentHexagons)
        h->setEnabled(false);
    for (auto &t : currentTokens)
        t->setEnabled(false);
    usePineconeButton->setEnabled(false);
    undoButton->setEnabled(false);
    replaceDuplicateButton->setEnabled(false);
}

void Board::unlock()
{
    for (auto &h : currentHexagons)
        h->setEnabled(true);
    // for(auto& t : currentTokens)
    //     t->setEnabled(true);
    usePineconeButton->setEnabled(true);
    undoButton->setEnabled(true);
    replaceDuplicateButton->setEnabled(true);
}

QPushButton *Board::getScoreButton() const
{
    return scoreButton;
}

QPushButton *Board::getForceEndTurn() const
{
    return forceEndTurn;
}

QDialog *Board::getPineconeDialog() const
{
    return pineconeDialog;
}

void Board::showEnlargedImage(const QString &imagePath)
{
    QPixmap pixmap(imagePath);
    if (pixmap.isNull())
    {
        // qDebug() << "Greška pri učitavanju slike:" << imagePath;
        return;
    }

    QLabel *imageLabel = new QLabel(parentWidget);
    imageLabel->setPixmap(pixmap.scaled(440, 436, Qt::KeepAspectRatio));
    imageLabel->setAlignment(Qt::AlignCenter);

    QDialog *imageDialog = new QDialog(parentWidget);
    imageDialog->setModal(true);

    QFileInfo fileInfo(imagePath);
    QString   imageName = fileInfo.baseName();

    imageDialog->setWindowTitle(imageName);
    QVBoxLayout *layout = new QVBoxLayout();
    layout->addWidget(imageLabel);
    imageDialog->setLayout(layout);

    imageDialog->exec();
}

QPushButton *Board::getLeftArrowButton() const
{
    return leftArrowButton;
}

QPushButton *Board::getUndoButton() const
{
    return undoButton;
}

QPushButton *Board::getRulesButton() const
{
    return rulesButton;
}

QPushButton *Board::getRightArrowButton() const
{
    return rightArrowButton;
}

QPushButton *Board::getFreeChoiceButton() const
{
    return freeChoiceButton;
}

QPushButton *Board::getReplaceTokensButton() const
{
    return replaceTokensButton;
}
