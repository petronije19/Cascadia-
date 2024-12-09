#ifndef HEXAGON_H
#define HEXAGON_H

#include <QGraphicsPolygonItem>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "tiledata.h"
#include <QStringList>  // Dodato za listu slika
#include <QGraphicsPixmapItem> // Za prikaz slika


class Hexagon : public QGraphicsPolygonItem {
public:
    Hexagon(bool isOnLeft, float hexagonSize, int row, int col);
    ~Hexagon();

    void drawHexagon(int row, int col, QGraphicsScene *scene);
    void drawHexagonView(int col, QGraphicsScene *scene);
    TileData *getTileData() const;

protected:
    // Dodato za detekciju klika na heksagon
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;

private:
    float hexagonSize;
    QVector<QPointF> hexagonVertices;
    TileData *tileData;

    // Dodato: statička lista slika
    static const QStringList imagePaths;  // Lista slika
    QPixmap currentPixmap;  // Trenutno postavljena slika
    QGraphicsPixmapItem *pixmapItem; // Novi item za sliku
};

#endif // HEXAGON_H
