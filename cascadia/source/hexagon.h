#ifndef HEXAGON_H
#define HEXAGON_H

#include <QGraphicsPolygonItem>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "tiledata.h"

class Hexagon : public QObject, public QGraphicsPolygonItem {
    Q_OBJECT
public:
    Hexagon(bool isOnLeft, float hexagonSize, int row, int col);
    ~Hexagon();

    void drawHexagon(int row, int col, QGraphicsScene *scene);
    void drawHexagonView(int col, QGraphicsScene *scene);
    TileData *getTileData() const;
    void setTileData(bool placedTile, bool isValid, QString placedToken, QVector<QString> animals, QVector<QString> habitats, int rotation);

signals:
    void tileDataSet(int row, int col);

private:
    float hexagonSize;
    QVector<QPointF> hexagonVertices;
    TileData *tileData;
};

#endif // HEXAGON_H
