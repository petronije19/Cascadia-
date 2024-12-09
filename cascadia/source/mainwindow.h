#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVBoxLayout>
#include <QGraphicsScene>
#include <QGraphicsView>
#include <QGraphicsProxyWidget>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QVBoxLayout>
#include <QObject>
#include <QFileInfo>
#include <QVector>

#include "board.h"
#include "lobbyView.h"
#include "serverservice.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class CascadiaGame;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    QString getBackgroundColor() const;
    QString getbuttonStyle() const;
    Ui::CascadiaGame* getUi() const;
    void createLobby();
    void joinLobby();

public slots:
    void backToMainMenu();

private slots:
    void singlePlayer();
    void multiPlayer();
    void displayRules();
    void settings();
    void exitGame();


private:
    Ui::CascadiaGame *ui;
    Board *board;

    QString backgroundColor;
    QString buttonStyle;
    void setupMainMenu(QWidget *currentWidget, QVector<QPushButton*> &buttons);
    void connectButtons(QVector<QPushButton*> buttons);

    // zameniti sa signalom i slotom
    friend class Lobby;
    ServerService *serverService;
};
#endif // MAINWINDOW_H
