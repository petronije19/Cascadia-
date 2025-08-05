#ifndef RESULTSWINDOW_H
#define RESULTSWINDOW_H

#include "player.h"
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QWidget>

class resultsWindow : public QWidget {
  Q_OBJECT

public:
  explicit resultsWindow(QWidget *parent = nullptr);
  ~resultsWindow();
  void populateResults(const QVector<QPair<Player *, QVector<int>>> &results);

private:
  QTableWidget *m_table;
  QPushButton *m_closeButton;
  QLabel *m_winnerLabel;
};

#endif // RESULTSWINDOW_H
