#ifndef HEXAGON_H
#define HEXAGON_H

#include <QGraphicsPolygonItem>
#include <QGraphicsScene>
#include <QVector>
#include <QPointF>
#include "tiledata.h"
#include <QStringList>
#include <QPixmap>

class Hexagon : public QObject, public QGraphicsPolygonItem {
    Q_OBJECT
public:
    Hexagon(bool isOnLeft, float hexagonSize, int row, int col);
    ~Hexagon();

    void drawHexagon(int row, int col, QGraphicsScene *scene);
    void drawHexagonView(int col, QGraphicsScene *scene);
    TileData *getTileData() const;
    void setTileData(int id, bool placedTile, bool isValid, QString placedToken, QVector<QString> animals, QVector<QString> habitats, int rotation);

    void setCurrentPixmap(const QPixmap &newCurrentPixmap);

    QPixmap generateImage(QVector<QString> animals, QVector<QString> habitats, int rotation, QString placedToken);

    QPointF getPolygonCenter() const;

    void drawAnimalImages(QPainter &painter, const QVector<QPointF> &positions, const QVector<QString> &animals, int animalSize, bool placed);

signals:
    void hexagonClicked(Hexagon* hexagon);
    void tileDataSet(int row, int col);

protected:
    void mousePressEvent(QGraphicsSceneMouseEvent *event) override;
    void paint(QPainter *painter, const QStyleOptionGraphicsItem *option, QWidget *widget) override;

private:
    float hexagonSize;
    QVector<QPointF> hexagonVertices;
    TileData *tileData;
    static const QStringList imagePaths;
    QPixmap currentPixmap;
};

#endif // HEXAGON_H
