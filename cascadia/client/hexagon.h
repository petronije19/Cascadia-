#ifndef HEXAGON_H
#define HEXAGON_H

#include <QPointF>
#include <QColor>
#include <QGraphicsPolygonItem>
#include <QPolygonF>

class Hexagon : public QPolygonF
{
private:
    float size;

public:
    Hexagon(int q, int r, float size, QColor color = QColor(Qt::gray));

    int getQ() const;
    int getR() const;
    QPointF getCenter() const;
    QVector<QPointF> getVertices() const;
    void drawHexagon() const;

    void setColor(const QColor& color);
    QColor getColor() const;
};

#endif // HEXAGON_H
