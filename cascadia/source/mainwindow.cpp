#include "mainwindow.h"

#include <QDebug>
#include <QDesktopServices>
#include <QInputDialog>
#include <QLineEdit>
#include <QPushButton>

#include "./ui_mainwindow.h"
#include "game.h"
#include "gameGui.h"
#include "lobbyView.h"
#include "setupGame.h"
#include "setupPlayers.h"

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent), ui(new Ui::CascadiaGame)
{
    ui->setupUi(this);
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
    backgroundColor = QString("#b05e27");
    board           = nullptr;
    settings        = new Settings();

    ui->stackedWidget->setStyleSheet(
        QString("QWidget { background-color: %1; }").arg(backgroundColor));

    QColor buttonColor(backgroundColor);
    buttonColor = buttonColor.darker(120);
    buttonStyle = QString("QPushButton {"
                          "   background-color: %1;"
                          "   border: 4px solid #333333;"
                          "   color: white;"
                          "   font-size: 16px;"
                          "   font-weight: bold;"
                          "}"
                          "QPushButton:hover { background-color: rgba(255, 255, 255, 30); }")
                      .arg(buttonColor.name());

    QVector<QPushButton *> mainBtns;
    setupMainMenu(ui->stackedWidget->widget(0), mainBtns);
    connectButtons(mainBtns);
}

MainWindow::~MainWindow()
{
    delete ui;
    delete settings;
}

QString MainWindow::getBackgroundColor() const
{
    return backgroundColor;
}

Ui::CascadiaGame *MainWindow::getUi() const
{
    return ui;
}

void MainWindow::setupMainMenu(QWidget *currentWidget, QVector<QPushButton *> &buttons)
{
    if (currentWidget)
    {
        QVBoxLayout *VBLayout = new QVBoxLayout();
        VBLayout->setSpacing(7);
        VBLayout->setContentsMargins(0, 0, 0, 0);

        QStringList buttonLabels = {"Start Game", "Multiplayer", "Rules", "Settings", "Exit"};
        for (const QString &label : buttonLabels)
        {
            QPushButton *button = new QPushButton(label);
            button->setFixedSize(200, 50);
            button->setStyleSheet(buttonStyle);
            VBLayout->addWidget(button, 0, Qt::AlignHCenter);
            buttons.append(button);
        }

        /*if (currentWidget->layout()) {
          QLayout *layout = currentWidget->layout();
          QLayoutItem *item;
          while ((item = layout->takeAt(0)) != nullptr) {
            if (item->widget())
              item->widget()->setParent(nullptr);
            delete item;
          }
          currentWidget->setLayout(nullptr);
          // layout->deleteLater();
        }*/
        if (currentWidget->layout())
            delete currentWidget->layout();

        currentWidget->setLayout(VBLayout);
    }
    else
    {
        // qDebug() << "Main Menu Widget not initialized!";
    }
}

void MainWindow::connectButtons(QVector<QPushButton *> &buttons)
{
    connect(buttons[0], &QPushButton::clicked, this, &MainWindow::singlePlayer);
    connect(buttons[1], &QPushButton::clicked, this, &MainWindow::multiPlayer);
    connect(buttons[2], &QPushButton::clicked, this, &MainWindow::displayRules);
    connect(buttons[3], &QPushButton::clicked, this, &MainWindow::settingsWindow);
    connect(buttons[4], &QPushButton::clicked, this, &MainWindow::exitGame);
}

void MainWindow::singlePlayer()
{
    ui->stackedWidget->setCurrentIndex(1);

    QWidget *gameWidget = ui->stackedWidget->widget(1);
    /*if (gameWidget->layout()) {
      QLayout *layout = gameWidget->layout();
      QLayoutItem *item;
      while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget())
          item->widget()->setParent(nullptr);
        delete item;
      }
      // delete layout;
    }*/
    if (gameWidget->layout())
        delete gameWidget->layout();

    controller->startSinglePlayerGame();
}

void MainWindow::multiPlayer()
{
    ui->stackedWidget->setCurrentIndex(2);

    QWidget *page = ui->stackedWidget->widget(2);
    /*if (page->layout()) {
      QLayout *layout = page->layout();
      QLayoutItem *item;
      while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget()) {
          item->widget()->setParent(nullptr);
        }
        delete item;
      }
      page->setLayout(nullptr);
      // layout->deleteLater();
    }*/
    if (page->layout())
        delete page->layout();

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(7);
    VBLayout->setContentsMargins(0, 0, 0, 0);

    QVector<QPushButton *> btns;
    QStringList            buttonLabels = {"Create Lobby", "Join Lobby", "Back"};
    for (const QString &label : buttonLabels)
    {
        QPushButton *button = new QPushButton(label);
        button->setFixedSize(200, 50);
        button->setStyleSheet(buttonStyle);
        btns.append(button);
        VBLayout->addWidget(button, 0, Qt::AlignHCenter);
    }
    ui->stackedWidget->widget(2)->setLayout(VBLayout);

    // QObject::connect(btns[0], &QPushButton::clicked, controller,
    // &Controller::createLobby);
    QObject::connect(btns[0], &QPushButton::clicked, this, &MainWindow::onCreateLobbyClicked);
    QObject::connect(btns[1], &QPushButton::clicked, controller, &Controller::joinLobby);
    QObject::connect(btns[2], &QPushButton::clicked, this, &MainWindow::backToMainMenu);
}

void MainWindow::displayRules()
{
    QUrl url("https://drive.google.com/file/d/1fY8-__M2f0QSxvBi0P2oycG6F0l1yJiI/view");

    if (!QDesktopServices::openUrl(url))
    {
        // qDebug() << "Failed to open PDF.";
    }
}

Settings *MainWindow::getSettings() const
{
    return settings;
}

QString MainWindow::getButtonStyle() const
{
    return buttonStyle;
}

void MainWindow::settingsWindow()
{
    ui->stackedWidget->setCurrentIndex(5);

    QWidget *page = ui->stackedWidget->widget(5);
    /*if (page->layout()) {
      QLayout *layout = page->layout();
      QLayoutItem *item;
      while ((item = layout->takeAt(0)) != nullptr) {
        if (item->widget()) {
          item->widget()->setParent(nullptr);
        }
        delete item;
      }
      page->setLayout(nullptr);
      // layout->deleteLater();
    }*/
    if (page->layout())
        delete page->layout();

    QVBoxLayout *VBLayout = new QVBoxLayout();
    VBLayout->setSpacing(30);
    VBLayout->setContentsMargins(0, 0, 0, 0);
    VBLayout->setAlignment(Qt::AlignCenter);
    settings->getToggleButton()->setStyleSheet(buttonStyle);
    VBLayout->addWidget(settings->getToggleButton(), 0, Qt::AlignHCenter);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->setSpacing(20);
    settings->getDecreaseButton()->setStyleSheet(buttonStyle);
    buttonLayout->addWidget(settings->getDecreaseButton(), 0, Qt::AlignHCenter);
    buttonLayout->addWidget(settings->getVolumeLabel(), 0, Qt::AlignHCenter);
    settings->getIncreaseButton()->setStyleSheet(buttonStyle);
    buttonLayout->addWidget(settings->getIncreaseButton(), 0, Qt::AlignHCenter);
    VBLayout->addLayout(buttonLayout);

    QHBoxLayout *bottomLayout = new QHBoxLayout();
    bottomLayout->setContentsMargins(0, 70, 0, 0);
    settings->getBackButton()->setStyleSheet(buttonStyle);
    bottomLayout->addWidget(settings->getBackButton(), 0, Qt::AlignLeft);
    VBLayout->addLayout(bottomLayout);

    ui->stackedWidget->widget(5)->setLayout(VBLayout);
    QObject::connect(settings->getBackButton(), &QPushButton::clicked, this,
                     &MainWindow::backToMainMenu);
    QObject::connect(settings->getToggleButton(), &QPushButton::clicked, settings,
                     &Settings::toggleMusic);
    QObject::connect(settings->getIncreaseButton(), &QPushButton::clicked, settings,
                     &Settings::increaseVolume);
    QObject::connect(settings->getDecreaseButton(), &QPushButton::clicked, settings,
                     &Settings::decreaseVolume);
}

void MainWindow::exitGame()
{
    close();
}

Board *MainWindow::getBoard() const
{
    return board;
}

void MainWindow::setBoard(Board *board)
{
    this->board = board;
}

void MainWindow::setController(Controller *controller)
{
    this->controller = controller;
}

void MainWindow::backToMainMenu()
{
    ui->stackedWidget->setCurrentIndex(0);
    setFixedSize(800, 600);
}

void MainWindow::onCreateLobbyClicked()
{
    bool ok;

    QInputDialog inputDialog;
    inputDialog.setWindowTitle(tr("Enter Username"));
    inputDialog.setLabelText(tr("Username:"));
    inputDialog.setTextValue("");

    inputDialog.setStyleSheet("QInputDialog {"
                              "   background-color: #f6d57c;"
                              "   font-weight: bold;"
                              "}"
                              "QInputDialog QPushButton {"
                              "   background-color: #934e20;"
                              "   border: 2px solid #333333;"
                              "   color: white;"
                              "   font-size: 16px;"
                              "   font-weight: bold;"
                              "   min-width: 50px;"
                              "   min-height: 30px;"
                              "}"
                              "QInputDialog QPushButton:hover {"
                              "   background-color: #bf7c3f;"
                              "}"
                              "QInputDialog QLabel {"
                              "   font-size: 16px;"
                              "   color: #333333;"
                              "}"
                              "QInputDialog QLineEdit {"
                              "   font-size: 16px;"
                              "   border: 2px solid #333333;"
                              "   padding: 5px;"
                              "   background-color: white;"
                              "   color: black;"
                              "}");

    if (inputDialog.exec() == QDialog::Accepted)
    {
        QString username = inputDialog.textValue();
        if (!username.isEmpty())
        {
            controller->createLobby(username);
        }
    }
}

QString MainWindow::showDialogForUsername()
{
    QDialog dialog(this);
    dialog.setWindowTitle("Dobrodošli");

    QVBoxLayout *layout = new QVBoxLayout(&dialog);
    QLabel      *label  = new QLabel("Dobrodošli u igru! Unesite korisničko ime:", &dialog);
    layout->addWidget(label);

    QLineEdit *lineEdit = new QLineEdit(&dialog);
    lineEdit->setPlaceholderText("Unesite ime...");
    layout->addWidget(lineEdit);

    QPushButton *okButton     = new QPushButton("OK", &dialog);
    QPushButton *cancelButton = new QPushButton("Cancel", &dialog);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(okButton);
    buttonLayout->addWidget(cancelButton);
    layout->addLayout(buttonLayout);

    dialog.setStyleSheet("QDialog {"
                         "   background-color: #f6d57c;"
                         "   font-weight: bold;"
                         "}"
                         "QPushButton {"
                         "   background-color: #934e20;"
                         "   border: 2px solid #333333;"
                         "   color: white;"
                         "   font-size: 16px;"
                         "   font-weight: bold;"
                         "   min-width: 50px;"
                         "   min-height: 30px;"
                         "}"
                         "QPushButton:hover {"
                         "   background-color: #bf7c3f;"
                         "}"
                         "QLineEdit {"
                         "   font-size: 16px;"
                         "   border: 2px solid #333333;"
                         "   padding: 5px;"
                         "   background-color: white;"
                         "   color: black;"
                         "}");

    QObject::connect(okButton, &QPushButton::clicked, &dialog,
                     [lineEdit, &dialog]()
                     {
                         if (!lineEdit->text().isEmpty())
                         {
                             dialog.accept();
                         }
                     });

    QObject::connect(cancelButton, &QPushButton::clicked, &dialog, &QDialog::reject);

    int result = dialog.exec();

    if (result == QDialog::Accepted && !lineEdit->text().isEmpty())
    {
        return lineEdit->text();
    }
    else
    {
        backToMainMenu();
        return QString();
    }
}
