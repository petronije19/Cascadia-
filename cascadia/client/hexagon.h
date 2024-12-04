#ifndef HEXAGON_H
#define HEXAGON_H

#include <QGraphicsPolygonItem>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "placedtiledata.h"

class Hexagon : public QGraphicsPolygonItem {
public:
    Hexagon(bool isOnLeft, float hexagonSize, int row, int col);
    ~Hexagon();

    void drawHexagon(int row, int col, QGraphicsScene *scene);
    void drawHexagonView(int col, QGraphicsScene *scene);
    PlacedTileData *getTileData() const;

private:
    float hexagonSize;
    QVector<QPointF> hexagonVertices;
    PlacedTileData *tileData;
};

#endif // HEXAGON_H
