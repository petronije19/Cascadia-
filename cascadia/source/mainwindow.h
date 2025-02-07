#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "controller.h"
#include "board.h"
#include "lobbyView.h"
#include "serverservice.h"
#include "clientservice.h"
#include "settings.h"

#include <QMainWindow>
#include <QVBoxLayout>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QVBoxLayout>
#include <QObject>
#include <QFileInfo>
#include <QVector>
#include "controller.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class CascadiaGame;
}
QT_END_NAMESPACE

class Controller;
class LobbyView;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QString getBackgroundColor() const;
    QString getButtonStyle() const;
    Ui::CascadiaGame* getUi() const;
    Settings *getSettings() const;
    QString showDialogForUsername();

    // quint16 getCurrentPort() const;
    void setController(Controller *controller);

    Board *getBoard() const;
    void setBoard(Board*);

public slots:
    void backToMainMenu();
    void onCreateLobbyClicked();


private slots:
    void singlePlayer();
    void multiPlayer();
    void displayRules();
    void settingsWindow();
    void exitGame();

private:
    Ui::CascadiaGame *ui;
    Settings *settings;
    Board *board;
    Controller *controller;

    // LobbyView *lobbyView;
    //TODO: premestiti u Controller
    // ServerService *serverService;
    // ClientService *clientService;
    // quint16 currentPort = 12345;

    QString backgroundColor;
    QString buttonStyle;

    void setupMainMenu(QWidget *currentWidget, QVector<QPushButton*>& buttons);
    void connectButtons(QVector<QPushButton*>& buttons);

    friend class LobbyView;
};
#endif // MAINWINDOW_H
