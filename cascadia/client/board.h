#ifndef BOARD_H
#define BOARD_H

#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QVBoxLayout>
#include "hexagongrid.h"

class Board {
public:
    Board(QObject *parent, QString col);
    void createBoard();
    QGraphicsView *createTopView();
    QGraphicsView *createCentralView();
    QGraphicsView *createBottomView();
    QGraphicsView *createRightSideView();
    QGraphicsView *createLeftSideView();
    void showEnlargedImage(const QString &imagePath);

private:
    QObject *parent;
    QString backgroundCol;
    HexagonGrid* hexagonGrid;

};

#endif // BOARD_H
