#include "lobby.h"
#include "mainwindow.h"

Lobby::Lobby(QWidget *parent)
    : parentWidget(dynamic_cast<QWidget*>(parent)) {

    server = nullptr;
}

Lobby::~Lobby() {

}

void Lobby::createLobby() {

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
        page->setLayout(nullptr);
        delete oldLayout;
    }

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);

    QVector<QPushButton*> btns;
    QStringList buttonLabels = {"Start Game", "Back"};
    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);

        // naslediti od klase mainwindow

        // MainWindow* mainWindow = dynamic_cast<MainWindow *> (parentWidget);
        // QString backgroundColor = mainWindow->getBackgroundColor();

        // QColor buttonColor(QString("#b05e27"));
        // buttonColor = buttonColor.darker(120);
        // buttonStyle = QString("QPushButton {"
        //                       "   background-color: %1;"
        //                       "   border: 4px solid #333333;"
        //                       "   color: white;"
        //                       "   font-size: 16px;"
        //                       "   padding: 10px;"
        //                       "}"
        //                       ).arg(buttonColor.name());
        // button->setStyleSheet(buttonStyle);

        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    page->setLayout(VBLayout);

    QObject::connect(btns[0], &QPushButton::clicked, this, &Lobby::on_btnStartGame_clicked);
    QObject::connect(btns[1], &QPushButton::clicked, dynamic_cast<MainWindow*>(parentWidget), &MainWindow::backToMainMenu);
}

void Lobby::joinLobby() {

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
        page->setLayout(nullptr);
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
    for (const QString &label : buttonLabels) {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        // button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    page->setLayout(VBLayout);

    QObject::connect(btns[1], &QPushButton::clicked, dynamic_cast<MainWindow*>(parentWidget), &MainWindow::backToMainMenu);
}

void Lobby::on_btnStartGame_clicked() {

    if (server == nullptr) {
        Ui::CascadiaGame* ui = dynamic_cast<MainWindow*>(parentWidget)->getUi();
        auto port = std::atoi("12345");
        server = new Server(port);

        connect(server, &Server::newClientConnected, this, &Lobby::on_newClientConnected);
        connect(server, &Server::clientDisconnect, this, &Lobby::on_clientDisconnected);
    }

    auto state = (server->isStarted()) ? "1" : "0";
    QLabel *lblConnectionStatus = new QLabel("Connection Status");
    lblConnectionStatus->setProperty("state", state);

    // TODO: dodati style
    // style()->polish(ui->lblConnectionStatus);
}

void Lobby::on_newClientConnected() {

}

void Lobby::on_clientDisconnected() {

}
