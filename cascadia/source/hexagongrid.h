#ifndef HEXAGONGRID_H
#define HEXAGONGRID_H

#include <QGraphicsPolygonItem>
#include <QGraphicsScene>
#include <QPointF>
#include <QPolygonF>
#include <QVector>

#include "hexagon.h"
#include "serializable.h"

class HexagonGrid
{
  public:
    HexagonGrid(int rows, int cols, float hexagonSize);
    HexagonGrid();
    HexagonGrid(const HexagonGrid &other);
    ~HexagonGrid();

    void                         drawGrid(QGraphicsScene *scene);
    void                         setValidNeighbours(int row, int col);
    QVector<std::pair<int, int>> getNeighbours(int row, int col);
    QVector<QVector<Hexagon *>> &getTiles();
    void                         drawSelectableTiles();
    int                          getRows() const;
    int                          getCols() const;

  private:
    int                         rows;
    int                         cols;
    float                       hexSize;
    QVector<QVector<Hexagon *>> boardTiles;

    void initializeHexagons();
};

#endif // HEXAGONGRID_H
