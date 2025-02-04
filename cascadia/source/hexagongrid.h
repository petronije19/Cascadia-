#ifndef HEXAGONGRID_H
#define HEXAGONGRID_H

#include <QGraphicsPolygonItem>
#include <QPolygonF>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "hexagon.h"
#include "serializable.h"

class HexagonGrid : public Serializable {

public:
    HexagonGrid(int rows, int cols, float hexagonSize);
    HexagonGrid();
    ~HexagonGrid();

    QVariant toVariant() const override;
    void fromVariant(const QVariant &variant) override;

    void drawGrid(QGraphicsScene *scene);
    void setValidNeighbours(int row, int col);
    QVector<std::pair<int, int>> getNeighbours(int row, int col);
    QVector<QVector<Hexagon *> > &getBoardTiles();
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
