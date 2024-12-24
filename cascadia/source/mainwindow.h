#ifndef MAINWINDOW_H
#define MAINWINDOW_H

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

QT_BEGIN_NAMESPACE
namespace Ui {
class CascadiaGame;
}
QT_END_NAMESPACE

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
    void createLobby();
    void joinLobby();
    Settings *getSettings() const;

    quint16 getCurrentPort() const;

public slots:
    void backToMainMenu();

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

    LobbyView *lobbyView;
    //TODO: premestiti u Controller
    ServerService *serverService;
    ClientService *clientService;
    quint16 currentPort = 12345;

    QString backgroundColor;
    QString buttonStyle;

    void setupMainMenu(QWidget *currentWidget, QVector<QPushButton*>& buttons);
    void connectButtons(QVector<QPushButton*>& buttons);

    friend class LobbyView;
};
#endif // MAINWINDOW_H
