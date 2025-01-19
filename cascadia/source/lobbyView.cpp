#include "lobbyView.h"
#include "mainwindow.h"
#include <QDebug>

LobbyView::LobbyView(QWidget *parent)
    : parentWidget(dynamic_cast<QWidget*>(parent)) {
}

LobbyView::~LobbyView() {

}

void LobbyView::renderHostView() {

    if (!parentWidget) return;

    QStackedWidget *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)
            ->findChild<QStackedWidget *>("stackedWidget")
        );

    if (!currentWidget) return;

    currentWidget->setCurrentIndex(3);

    QWidget *page = currentWidget->widget(3);
    if (!page) return;

    if (page->layout()) {
        QLayout *oldLayout = page->layout();

        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->setParent(nullptr);
            }
            delete item;
        }

        delete oldLayout;
    }

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(10, 10, 10, 10);

    clientListWidget = new QListWidget();
    clientListWidget->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    clientListWidget->setFixedSize(300, 250);

    QColor color(QString("#b05e27"));
    // color = color.darker(120);
    QString style = QString("QListWidget {"
                          "   background-color: %1;"
                          "   border: 4px solid #333333;"
                          "   color: white;"
                          "   font-size: 16px;"
                          "   font-weight: bold;"
                          "}"
                          ).arg(color.name());
    clientListWidget->setStyleSheet(style);

    QHBoxLayout *HBLayout = new QHBoxLayout();
    HBLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
    HBLayout->addWidget(clientListWidget);
    HBLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));

    VBLayout->addItem(HBLayout);

    QVector<QPushButton*> btns;
    QStringList buttonLabels = {"Start Game", "Back"};

    MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);

    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);

        QString buttonStyle = mainWindow->getButtonStyle();
        button->setStyleSheet(buttonStyle);

        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    page->setLayout(VBLayout);

    // TODO: QObject::connect(btns[0], &QPushButton::clicked, lobby, &Lobby::startGame);
    QObject::connect(btns[0], &QPushButton::clicked, this, &LobbyView::renderStartGameView);
    QObject::connect(btns[1], &QPushButton::clicked, this, &LobbyView::stopServerRequested);
}

void LobbyView::stopServerRequested() {

    emit stopServer();

    MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);
    mainWindow->backToMainMenu();
}

void LobbyView::renderStartGameView() {

    //server zna ko je sve igrac iz liste igraca
    //server ce proslediti signal game-u da inicijalizuje igru za svakog igraca
    //server ce proslediti signal da se renderuje board svakom igracu (trenutno se renderuje na klik)
    //ko ce da renderuje board?

    if (!parentWidget) return;

    QStackedWidget *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)
            ->findChild<QStackedWidget *>("stackedWidget")
        );


    currentWidget->setCurrentIndex(6);
    QWidget *page = currentWidget->widget(6);
    if (!page) return;

    if (page->layout()) {
        QLayout *oldLayout = page->layout();

        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->setVisible(false);
                item->widget()->setParent(nullptr);
            }
            delete item;
        }

        delete oldLayout;
    }

    MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);
    if (mainWindow) {
        if (mainWindow->board) {
            mainWindow->board = nullptr;
        }
        mainWindow->board = new Board(mainWindow, mainWindow->backgroundColor, new Player("David"));
        mainWindow->board->setIsMultiplayer(true);
        mainWindow->board->createBoard(6);

        connect(mainWindow->board, &Board::messageEntered, this, &LobbyView::handleMessage);
        connect(this, &LobbyView::displayMessage, mainWindow->board, &Board::on_messageReceived);
    }
    else {
        qWarning() << "Parent widget is not MainWindow!";
    }

    // MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);

    // page->setLayout(VBLayout);
    // page->update();

    // QObject::connect(backButton, &QPushButton::clicked, mainWindow, &MainWindow::backToMainMenu);
}

void LobbyView::setPort(quint16 port)
{
    this->port = port;
}

void LobbyView::handleMessage(const QString &message) {
    qDebug() << "Message entered: " << message;
    emit messageEntered(message);
}

void LobbyView::displayMessage(const QString& username, const QString &message) {
    emit displayMessage(username, message);
}

void LobbyView::renderConnectToHostView() {

    if (!parentWidget) return;

    QStackedWidget *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)
            ->findChild<QStackedWidget *>("stackedWidget")
        );

    currentWidget->setCurrentIndex(4);

    QWidget *page = currentWidget->widget(4);
    if (!page) return;

    if (page->layout()) {
        QLayout *oldLayout = page->layout();

        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->setParent(nullptr);
            }
            delete item;
        }

        delete oldLayout;
    }

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);
    VBLayout->setAlignment(Qt::AlignCenter);

    QLabel *usernameLabel = new QLabel("Enter Username:");
    usernameLabel->setAlignment(Qt::AlignHCenter);
    usernameLabel->setStyleSheet("font-size: 16px; color: white;");
    VBLayout->addWidget(usernameLabel, 0, Qt::AlignHCenter);

    QLineEdit *usernameInput = new QLineEdit();
    usernameInput->setFixedSize(200, 30);
    usernameInput->setStyleSheet("font-size: 16px;");
    VBLayout->addWidget(usernameInput, 0, Qt::AlignHCenter);

    QLabel *ipLabel = new QLabel("Enter Server IP Address:");
    ipLabel->setAlignment(Qt::AlignHCenter);
    ipLabel->setStyleSheet("font-size: 16px; color: white;");
    VBLayout->addWidget(ipLabel, 0, Qt::AlignHCenter);

    QLineEdit *ipInput = new QLineEdit();
    ipInput->setFixedSize(200, 30);
    ipInput->setPlaceholderText("e.g. 192.168.1.1");
    ipInput->setStyleSheet("font-size: 16px;");
    VBLayout->addWidget(ipInput, 0, Qt::AlignHCenter);

    QSpacerItem *spacer = new QSpacerItem(0, 20, QSizePolicy::Minimum, QSizePolicy::Fixed);
    VBLayout->addSpacerItem(spacer);

    QVector<QPushButton*> btns;
    QStringList buttonLabels = {"Join Game", "Back"};

    MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);
    QString buttonStyle = mainWindow->getButtonStyle();

    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    page->setLayout(VBLayout);

    QObject::connect(btns[0], &QPushButton::clicked, this, [this, ipInput, usernameInput]() {
        QString serverIp = ipInput->text();
        QString username = usernameInput->text();
        emit usernameChanged(username);
        if (serverIp.isEmpty()) {
            qDebug() << "Server IP is empty!";
            return;
        }
        if (username.isEmpty()) {
            qDebug() << "Username is empty!";
            return;
        }
        qDebug() << "Connect Join Game button to server";
        qDebug() << "Port: " << port;

        emit connectToServer(serverIp, port, username);
    });

    QObject::connect(btns[1], &QPushButton::clicked, mainWindow, &MainWindow::backToMainMenu);
}

void LobbyView::addClientToList(const QString &username) {
    clientListWidget->addItem(username);
}

void LobbyView::renderClientWaitingView() {

    if (!parentWidget) return;

    QStackedWidget *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)
            ->findChild<QStackedWidget *>("stackedWidget")
        );

    currentWidget->setCurrentIndex(6);

    QWidget *page = currentWidget->widget(6);
    if (!page) return;

    // ne radi kada se brise ovako
    // if (page->layout()) {
    //     QLayout *oldLayout = page->layout();
    //     QLayoutItem *item;
    //     while ((item = oldLayout->takeAt(0)) != nullptr) {
    //         if (item->widget()) {
    //             item->widget()->setParent(nullptr);
    //         }
    //         delete item;
    //     }
    //     delete oldLayout;
    // }

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(10);
    VBLayout->setContentsMargins(20, 20, 20, 20);
    VBLayout->setAlignment(Qt::AlignCenter);

    QLabel *waitingLabel = new QLabel("Waiting for other players...");
    waitingLabel->setAlignment(Qt::AlignCenter);
    waitingLabel->setStyleSheet("font-size: 18px; color: white;");
    VBLayout->addWidget(waitingLabel, 0, Qt::AlignCenter);

    QSpacerItem *spacer = new QSpacerItem(0, 10, QSizePolicy::Minimum, QSizePolicy::Fixed);
    VBLayout->addItem(spacer);

    QMovie *loadingGif = new QMovie("://resources/icons and sound/loading.gif");
    if (!loadingGif->isValid()) {
        qDebug() << "GIF could not be loaded!";
    } else {
        loadingGif->start();
    }
    loadingGif->setScaledSize(QSize(40, 40));
    connect(loadingGif, &QMovie::finished, this, [](){
        qDebug() << "GIF finished!";
    });

    QLabel *loadingLabel = new QLabel();
    loadingLabel->resize(40, 40);
    loadingLabel->setAlignment(Qt::AlignCenter);
    loadingLabel->setMovie(loadingGif);
    loadingGif->start();
    VBLayout->addWidget(loadingLabel, 0, Qt::AlignCenter);

    VBLayout->addItem(spacer);

    QPushButton *cancelButton = new QPushButton("Cancel");
    cancelButton->setFixedSize(150, 40);
    cancelButton->setStyleSheet("font-size: 16px; background-color: #d71b1b; color: white;");
    VBLayout->addWidget(cancelButton, 0, Qt::AlignCenter);

    page->setLayout(VBLayout);

    QObject::connect(cancelButton, &QPushButton::clicked, this, [this]() {
        emit cancelWaiting();
        MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);
        mainWindow->backToMainMenu();
    });
}

void LobbyView::removeClient() {
    clientListWidget->addItem("client disconnected");
}

void LobbyView::notifyHost() {

}

void LobbyView::returnToMainMenu() {

    if (!parentWidget) return;

    QStackedWidget *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)
            ->findChild<QStackedWidget *>("stackedWidget")
        );

    currentWidget->setCurrentIndex(4);

    QWidget *page = currentWidget->widget(4);
    if (!page) return;

    if (page->layout()) {
        QLayout *oldLayout = page->layout();
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr) {
            if (item->widget()) {
                item->widget()->setParent(nullptr);
            }
            delete item;
        }
        delete oldLayout;
    }

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(10);
    VBLayout->setContentsMargins(20, 20, 20, 20);
    VBLayout->setAlignment(Qt::AlignCenter);

    QLabel *label = new QLabel("The server has been shut down by the host. You have been disconnected.");
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("font-size: 18px; color: white;");
    VBLayout->addWidget(label, 0, Qt::AlignCenter);

    QSpacerItem *spacer = new QSpacerItem(0, 10, QSizePolicy::Minimum, QSizePolicy::Fixed);
    VBLayout->addItem(spacer);

    QPushButton *backButton = new QPushButton("Back");
    backButton->setFixedSize(150, 40);
    backButton->setStyleSheet("font-size: 16px; background-color: #d71b1b; color: white;");
    VBLayout->addWidget(backButton, 0, Qt::AlignCenter);

    page->setLayout(VBLayout);

    QObject::connect(backButton, &QPushButton::clicked, this, [this]() {
        MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);
        mainWindow->backToMainMenu();
    });
}
