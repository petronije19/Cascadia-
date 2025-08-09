#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QDialog>
#include <QFileInfo>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QLabel>
#include <QMainWindow>
#include <QObject>
#include <QPushButton>
#include <QVBoxLayout>
#include <QVector>

#include "board.h"
#include "clientservice.h"
#include "controller.h"
#include "lobbyView.h"
#include "serverservice.h"
#include "settings.h"

QT_BEGIN_NAMESPACE
namespace Ui
{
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
    QString           getBackgroundColor() const;
    QString           getButtonStyle() const;
    Ui::CascadiaGame *getUi() const;
    Settings         *getSettings() const;
    QString           showDialogForUsername();

    // quint16 getCurrentPort() const;
    void setController(Controller *controller);

    Board *getBoard() const;
    void   setBoard(Board *);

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
    Settings         *settings;
    Board            *board;
    Controller       *controller;
    QString           backgroundColor;
    QString           buttonStyle;

    void setupMainMenu(QWidget *currentWidget, QVector<QPushButton *> &buttons);
    void connectButtons(QVector<QPushButton *> &buttons);
    void cleanupNetwork();

    friend class LobbyView;
};
#endif // MAINWINDOW_H
