#ifndef HEXAGON_H
#define HEXAGON_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>

class Hexagon {
public:
    Hexagon(bool rotation, float hexagonSize);
    void drawHexagon(int x, int y, QGraphicsScene *scene);
    void drawHexagonView(int x, int y, QGraphicsScene *scene);
private:
    QVector<QPointF> hexagonVertices;
    bool rotation;
    float hexagonSize;
    QGraphicsPolygonItem* polygonItem;
};

#endif // HEXAGON_H
