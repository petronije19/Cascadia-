#ifndef HEXAGONGRID_H
#define HEXAGONGRID_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>

class HexagonGrid {
public:
    HexagonGrid(int rows, int cols, float hexagonSize);
    void drawGrid(QGraphicsScene *scene);
    void drawHexagon(int x, int y, QGraphicsScene *scene);

private:
    int rows;
    int cols;
    float hexagonSize;
    QVector<QPointF> hexagonVertices;
    QVector<QVector<QGraphicsPolygonItem*>> hexagons;

    void initializeHexagonVertices();
    void initializeHexagons();
};

#endif // HEXAGONGRID_H
