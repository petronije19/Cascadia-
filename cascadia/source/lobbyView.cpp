#include "LobbyView.h"
#include "mainwindow.h"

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
    VBLayout->addWidget(clientListWidget);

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
    QObject::connect(btns[1], &QPushButton::clicked, mainWindow, &MainWindow::backToMainMenu);
}

void LobbyView::renderStartGameView() {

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

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(0);
    VBLayout->setContentsMargins(20, 20, 20, 20);
    VBLayout->setAlignment(Qt::AlignCenter);


    //ovo sve treba da bude u Board (BoardView)
    chatBox = new QListWidget(this);
    messageInput = new QLineEdit(this);
    sendButton = new QPushButton("Send", this);
    backButton = new QPushButton("Back", this);

    messageInput->setFixedSize(200, 200);
    sendButton->setFixedSize(80, 30);
    backButton->setFixedSize(80, 30);

    VBLayout->addWidget(chatBox);
    VBLayout->addWidget(messageInput);
    VBLayout->addWidget(sendButton);
    VBLayout->addWidget(backButton);

    page->setLayout(VBLayout);
    page->update();

    QObject::connect(backButton, &QPushButton::clicked, mainWindow, &MainWindow::backToMainMenu);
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

    QLabel *ipLabel = new QLabel("Enter Server IP Address:");
    ipLabel->setAlignment(Qt::AlignHCenter);
    ipLabel->setStyleSheet("font-size: 16px; color: white;");
    VBLayout->addWidget(ipLabel, 0, Qt::AlignHCenter);

    QLineEdit *ipInput = new QLineEdit();
    ipInput->setFixedSize(200, 30);
    ipInput->setPlaceholderText("e.g. 192.168.1.1");
    ipInput->setStyleSheet("font-size: 16px;");
    VBLayout->addWidget(ipInput, 0, Qt::AlignHCenter);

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

    QObject::connect(btns[1], &QPushButton::clicked, mainWindow, &MainWindow::backToMainMenu);
}

void LobbyView::addClientToList()
{
    clientListWidget->addItem("new_client");
}

void LobbyView::displayMessage(const QString &message)
{
    chatBox->addItem(message);
}


