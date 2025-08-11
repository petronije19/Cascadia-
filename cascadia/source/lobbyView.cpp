#include "lobbyView.h"

#include <QDebug>

#include "mainwindow.h"

LobbyView::LobbyView(QWidget *parent) : parentWidget(dynamic_cast<QWidget *>(parent)) {}

LobbyView::~LobbyView() = default;

void LobbyView::renderHostView()
{
    if (!parentWidget)
        return;

    auto *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)->findChild<QStackedWidget *>("stackedWidget"));

    if (!currentWidget)
        return;

    currentWidget->setCurrentIndex(3);

    QWidget *page = currentWidget->widget(3);
    if (!page)
        return;

    if (page->layout())
    {
        QLayout     *oldLayout = page->layout();
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr)
        {
            if (item->widget())
            {
                item->widget()->deleteLater();
            }
            delete item;
        }
        page->setLayout(nullptr);
        oldLayout->deleteLater();
    }

    auto *VBLayout = new QVBoxLayout();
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
                            "}")
                        .arg(color.name());
    clientListWidget->setStyleSheet(style);

    auto *HBLayout = new QHBoxLayout();
    HBLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));
    HBLayout->addWidget(clientListWidget);
    HBLayout->addSpacerItem(new QSpacerItem(0, 0, QSizePolicy::Expanding, QSizePolicy::Minimum));

    auto *ipField = new QLineEdit(QString("IP Address: %1").arg(m_ipAddress));
    ipField->setReadOnly(true);
    ipField->setAlignment(Qt::AlignCenter);
    ipField->setStyleSheet("color: white; font-size: 14px; font-weight: bold; "
                           "background: transparent; border: none;");
    ipField->setContentsMargins(0, 0, 0, 0);

    VBLayout->addWidget(ipField);
    VBLayout->addItem(HBLayout);

    QVector<QPushButton *> btns;
    QStringList            buttonLabels = {"Start Game", "Back"};

    auto *mainWindow = dynamic_cast<MainWindow *>(parentWidget);

    for (const QString &label : buttonLabels)
    {
        auto *button = new QPushButton(label);
        button->setFixedSize(200, 50);

        QString buttonStyle = mainWindow->getButtonStyle();
        button->setStyleSheet(buttonStyle);

        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    page->setLayout(VBLayout);

    QObject::connect(btns[0], &QPushButton::clicked, this,
                     [this]()
                     {
                         renderStartGameView();

                         // poslati signal controlleru da zapocne igru
                         emit startMultiplayerGame();
                     });
    QObject::connect(btns[1], &QPushButton::clicked, this, &LobbyView::stopServerRequested);
}

void LobbyView::stopServerRequested()
{
    emit stopServer();

    auto *mainWindow = dynamic_cast<MainWindow *>(parentWidget);
    mainWindow->backToMainMenu();
}

void LobbyView::setIpAddress(const QString &newIpAddress)
{
    m_ipAddress = newIpAddress;
}

void LobbyView::renderStartGameView()
{
    if (!parentWidget)
        return;

    auto *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)->findChild<QStackedWidget *>("stackedWidget"));

    currentWidget->setCurrentIndex(6);
    QWidget *page = currentWidget->widget(6);
    if (!page)
        return;

    if (page->layout())
    {
        QLayout     *oldLayout = page->layout();
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr)
        {
            if (item->widget())
            {
                item->widget()->deleteLater();
            }
            delete item;
        }
        page->setLayout(nullptr);
        oldLayout->deleteLater();
    }

    auto *mainWindow = dynamic_cast<MainWindow *>(parentWidget);
    if (mainWindow)
    {
        if (mainWindow->board)
        {
            mainWindow->board = nullptr;
        }
    }
    // QObject::connect(backButton, &QPushButton::clicked, mainWindow,
    // &MainWindow::backToMainMenu);
}

void LobbyView::setPort(quint16 port)
{
    this->port = port;
}

void LobbyView::renderConnectToHostView()
{
    if (!parentWidget)
        return;

    auto *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)->findChild<QStackedWidget *>("stackedWidget"));

    currentWidget->setCurrentIndex(4);

    QWidget *page = currentWidget->widget(4);
    if (!page)
        return;

    if (page->layout())
    {
        QLayout     *oldLayout = page->layout();
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr)
        {
            if (item->widget())
            {
                item->widget()->deleteLater();
            }
            delete item;
        }
        page->setLayout(nullptr);
        oldLayout->deleteLater();
    }

    auto *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);
    VBLayout->setAlignment(Qt::AlignCenter);

    auto *usernameLabel = new QLabel("Enter Username:");
    usernameLabel->setAlignment(Qt::AlignHCenter);
    usernameLabel->setStyleSheet("font-size: 16px; color: white;");
    VBLayout->addWidget(usernameLabel, 0, Qt::AlignHCenter);

    auto *usernameInput = new QLineEdit();
    usernameInput->setFixedSize(200, 30);
    usernameInput->setStyleSheet("font-size: 16px;");
    VBLayout->addWidget(usernameInput, 0, Qt::AlignHCenter);

    auto *ipLabel = new QLabel("Enter Server IP Address:");
    ipLabel->setAlignment(Qt::AlignHCenter);
    ipLabel->setStyleSheet("font-size: 16px; color: white;");
    VBLayout->addWidget(ipLabel, 0, Qt::AlignHCenter);

    auto *ipInput = new QLineEdit();
    ipInput->setFixedSize(200, 30);
    ipInput->setText("192.168.185.1");
    // ipInput->setPlaceholderText("e.g. 192.168.185.1");
    ipInput->setStyleSheet("font-size: 16px;");
    VBLayout->addWidget(ipInput, 0, Qt::AlignHCenter);

    auto *spacer = new QSpacerItem(0, 20, QSizePolicy::Minimum, QSizePolicy::Fixed);
    VBLayout->addSpacerItem(spacer);

    QVector<QPushButton *> btns;
    QStringList            buttonLabels = {"Join Game", "Back"};

    auto   *mainWindow  = dynamic_cast<MainWindow *>(parentWidget);
    QString buttonStyle = mainWindow->getButtonStyle();

    for (const QString &label : buttonLabels)
    {
        auto *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    page->setLayout(VBLayout);

    QObject::connect(btns[0], &QPushButton::clicked, this,
                     [this, ipInput, usernameInput]()
                     {
                         QString serverIp = ipInput->text();
                         QString username = usernameInput->text();
                         emit    usernameChanged(username);
                         if (serverIp.isEmpty())
                         {
                             // qDebug() << "Server IP is empty!";
                             return;
                         }
                         if (username.isEmpty())
                         {
                             // qDebug() << "Username is empty!";
                             return;
                         }
                         // qDebug() << "Connect Join Game button to server";
                         // qDebug() << "Port: " << port;

                         emit connectToServer(serverIp, port, username);
                     });

    QObject::connect(btns[1], &QPushButton::clicked, mainWindow, &MainWindow::backToMainMenu);
}

void LobbyView::addClientToList(const QString &username)
{
    clientListWidget->addItem(username);
}

void LobbyView::renderClientWaitingView()
{
    if (!parentWidget)
        return;

    auto *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)->findChild<QStackedWidget *>("stackedWidget"));

    currentWidget->setCurrentIndex(7);

    QWidget *page = currentWidget->widget(7);
    if (!page)
        return;

    auto *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(10);
    VBLayout->setContentsMargins(20, 20, 20, 20);
    VBLayout->setAlignment(Qt::AlignCenter);

    auto *waitingLabel = new QLabel("Waiting for other players...");
    waitingLabel->setAlignment(Qt::AlignCenter);
    waitingLabel->setStyleSheet("font-size: 18px; color: white;");
    VBLayout->addWidget(waitingLabel, 0, Qt::AlignCenter);

    auto *spacer = new QSpacerItem(0, 10, QSizePolicy::Minimum, QSizePolicy::Fixed);
    VBLayout->addItem(spacer);

    auto *loadingGif = new QMovie("://resources/icons and sound/loading.gif", QByteArray(), this);
    if (!loadingGif->isValid())
    {
        // qDebug() << "GIF could not be loaded!";
    }
    else
    {
        loadingGif->start();
    }
    loadingGif->setScaledSize(QSize(40, 40));
    connect(loadingGif, &QMovie::finished, this, []() { /*qDebug() << "GIF finished!";*/ });

    auto *loadingLabel = new QLabel();
    loadingLabel->resize(40, 40);
    loadingLabel->setAlignment(Qt::AlignCenter);
    loadingLabel->setMovie(loadingGif);
    loadingGif->start();
    VBLayout->addWidget(loadingLabel, 0, Qt::AlignCenter);

    VBLayout->addItem(spacer);

    auto *cancelButton = new QPushButton("Cancel");
    cancelButton->setFixedSize(150, 40);
    cancelButton->setStyleSheet("font-size: 16px; background-color: #d71b1b; color: white;");
    VBLayout->addWidget(cancelButton, 0, Qt::AlignCenter);

    page->setLayout(VBLayout);

    QObject::connect(cancelButton, &QPushButton::clicked, this,
                     [this]()
                     {
                         emit  cancelWaiting();
                         auto *mainWindow = dynamic_cast<MainWindow *>(parentWidget);
                         mainWindow->backToMainMenu();
                     });
}

void LobbyView::removeClient()
{
    clientListWidget->addItem("client disconnected");
}

void LobbyView::notifyHost() {}

void LobbyView::returnToMainMenu()
{
    if (!parentWidget)
        return;

    auto *currentWidget = dynamic_cast<QStackedWidget *>(
        dynamic_cast<QMainWindow *>(parentWidget)->findChild<QStackedWidget *>("stackedWidget"));

    currentWidget->setCurrentIndex(4);

    QWidget *page = currentWidget->widget(4);
    if (!page)
        return;

    if (page->layout())
    {
        QLayout     *oldLayout = page->layout();
        QLayoutItem *item;
        while ((item = oldLayout->takeAt(0)) != nullptr)
        {
            if (item->widget())
            {
                item->widget()->deleteLater();
            }
            delete item;
        }
        page->setLayout(nullptr);
        oldLayout->deleteLater();
    }

    auto *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(10);
    VBLayout->setContentsMargins(20, 20, 20, 20);
    VBLayout->setAlignment(Qt::AlignCenter);

    auto *label =
        new QLabel("The server has been shut down by the host. You have been disconnected.");
    label->setAlignment(Qt::AlignCenter);
    label->setStyleSheet("font-size: 18px; color: white;");
    VBLayout->addWidget(label, 0, Qt::AlignCenter);

    auto *spacer = new QSpacerItem(0, 10, QSizePolicy::Minimum, QSizePolicy::Fixed);
    VBLayout->addItem(spacer);

    auto *backButton = new QPushButton("Back");
    backButton->setFixedSize(150, 40);
    backButton->setStyleSheet("font-size: 16px; background-color: #d71b1b; color: white;");
    VBLayout->addWidget(backButton, 0, Qt::AlignCenter);

    page->setLayout(VBLayout);

    QObject::connect(backButton, &QPushButton::clicked, this,
                     [this]()
                     {
                         auto *mainWindow = dynamic_cast<MainWindow *>(parentWidget);
                         mainWindow->backToMainMenu();
                     });
}
