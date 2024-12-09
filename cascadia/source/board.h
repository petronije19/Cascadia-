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
#include "token.h"

class Board : public QObject {
    Q_OBJECT
public:
    Board(QWidget *parent, const QString &backgroundColor);
    ~Board();
    void createBoard();
    QPushButton* getReplaceDuplicateButton() const;

//Dodato zbog slika na tokenima
//public slots:
//    void onTokenClicked(Token *token);  // Slot koji reaguje na klik na token


signals:
    void replaceDuplicateButtonClicked();


private:
    QWidget *parentWidget;
    QString backgroundColor;
    QPushButton *replaceDuplicateButton;
    HexagonGrid *hexagonGrid;
    QVector<QGraphicsView*> views;
    QVector<std::pair<int, int>> centralPositions;

    QGraphicsView *createTopView();
    QGraphicsView *createCentralView();
    QGraphicsView *createBottomView();
    QGraphicsView *createRightSideView();
    QGraphicsView *createLeftSideView();
    void showEnlargedImage(const QString &imagePath);
};

#endif // BOARD_H
