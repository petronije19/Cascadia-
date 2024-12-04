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

#include "hexagongrid.h"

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

private slots:
    void on_btSinglePlayer_clicked();
    void on_btMultiPlayer_clicked();
    void on_btRules_clicked();
    void on_btSettings_clicked();
    void on_btExit_clicked();
    //void on_pbBackSinglePlayer_clicked();
    void on_pbBackMultiPlayer_clicked();
    void on_pbBackRules_clicked();
    void on_pbBackSettings_clicked();
    void showEnlargedImage(const QString &imagePath);
private:
    Ui::CascadiaGame *ui;
    HexagonGrid* hexagonGrid;
    QString backgroundColor;
    QGraphicsView *createTopView();
    QGraphicsView *createCentralView();
    QGraphicsView *createBottomView();
    QGraphicsView *createRightSideView();
    QGraphicsView *createLeftSideView();
};
#endif // MAINWINDOW_H
