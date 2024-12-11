#pragma once
#ifndef BOARD_H
#define BOARD_H

#include <QObject>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGraphicsProxyWidget>
#include <QFileInfo>
#include <QMainWindow>
#include <QStackedWidget>
#include <QMessageBox>
#include "hexagongrid.h"
#include "gameGui.h"

//Dodato zbog slika na tokenima
#include <QGraphicsPixmapItem>

class Board : public QObject {
    Q_OBJECT
public:
    Board(QWidget *parent, const QString &backgroundColor);
    ~Board();
    void createBoard(int i);
    void createChatBox(QGraphicsScene *rightSideScene);

    QPushButton* getReplaceDuplicateButton() const;
    QVector<std::pair<int, int> > getCentralPositions() const;
    HexagonGrid *getHexagonGrid() const;
    QVector<Hexagon *> getCurrentHexagons() const;

signals:
    void replaceDuplicateButtonClicked();

private:
    QWidget *parentWidget;
    QString backgroundColor;
    QPushButton *replaceDuplicateButton;
    HexagonGrid *hexagonGrid;
    QVector<QGraphicsView*> views;
    QVector<std::pair<int, int>> centralPositions;
    QVector<Hexagon*> currentHexagons;

    QGraphicsView *createTopView();
    QGraphicsView *createCentralView();
    QGraphicsView *createBottomView();
    QGraphicsView *createRightSideView();
    QGraphicsView *createLeftSideView();
    void showEnlargedImage(const QString &imagePath);
    void showSettingsWindow();
};

#endif // BOARD_H
