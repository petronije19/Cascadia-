#ifndef HEXAGON_H
#define HEXAGON_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "placedtiledata.h"

class Hexagon {
public:
    Hexagon(bool isOnLeft, float hexagonSize, int row, int col);
    ~Hexagon();
    void drawHexagon(int x, int y, QGraphicsScene *scene);
    void drawHexagonView(int y, QGraphicsScene *scene);
private:
    PlacedTileData *tileData;
    QVector<QPointF> hexagonVertices;
    float hexagonSize;
    QGraphicsPolygonItem* polygonItem;
};

#endif // HEXAGON_H
