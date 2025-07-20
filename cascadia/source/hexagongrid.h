#ifndef HEXAGONGRID_H
#define HEXAGONGRID_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "hexagon.h"
#include "serializable.h"

class HexagonGrid {

public:
    HexagonGrid(int rows, int cols, float hexagonSize);
    HexagonGrid();
    ~HexagonGrid();

    void drawGrid(QGraphicsScene *scene);
    void setValidNeighbours(int row, int col);
    QVector<std::pair<int, int>> getNeighbours(int row, int col);
    QVector<QVector<Hexagon *> > &getTiles();
    void drawSelectableTiles();
    int getRows() const;
    int getCols() const;

private:
    int rows;
    int cols;
    float hexSize;
    QVector<QVector<Hexagon*>> boardTiles;

    void initializeHexagons();
};

#endif // HEXAGONGRID_H
