#ifndef RESULTSWINDOW_H
#define RESULTSWINDOW_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include"player.h"

class resultsWindow : public QWidget {
    Q_OBJECT

public:
    explicit resultsWindow(QWidget *parent = nullptr);
    void populateResults(const QVector<QPair<Player*, QVector<int>>> &results) ;

private:
    QTableWidget *m_table;
    QPushButton *m_closeButton;
};

#endif // RESULTSWINDOW_H
