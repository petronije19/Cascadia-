#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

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
    void on_pbBackSinglePlayer_clicked();
    void on_pbBackMultiPlayer_clicked();
    void on_pbBackRules_clicked();
    void on_pbBackSettings_clicked();

private:
    Ui::CascadiaGame *ui;
};
#endif // MAINWINDOW_H
