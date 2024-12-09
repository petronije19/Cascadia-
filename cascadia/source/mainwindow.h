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
#include "settings.h"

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

    QString getButtonStyle() const;

    Settings *getSettings() const;

    QWidget *getSettingsWidget() const;

private slots:
    void singlePlayer();
    void multiPlayer();
    void displayRules();
    void settingsWindow();
    void exitGame();
    void backToMainMenu();
    void createLobbyWindow();
    void joinLobbyWindow();

private:
    Ui::CascadiaGame *ui;
    Settings *settings;
    Board *board;
    QString backgroundColor;
    QString buttonStyle;
    void setupMainMenu(QWidget *currentWidget, QVector<QPushButton*> &buttons);
    void connectButtons(QVector<QPushButton*> buttons);
    QWidget *settingsWidget;
};
#endif // MAINWINDOW_H
