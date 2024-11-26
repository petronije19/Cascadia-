#ifndef HEXAGONGRID_H
#define HEXAGONGRID_H

#include <QWidget>
#include "Hexagon.h"

class HexagonGrid : public QWidget {
    Q_OBJECT

private:
    int rows;
    int cols;
    float hexagonSize;
    QVector<Hexagon> hexagons;

protected:
    void paintEvent(QPaintEvent* event) override;

public:
    HexagonGrid(int rows, int cols, float hexagonSize, QWidget* parent = nullptr);
    Hexagon* getHexagonAt(int q, int r);
    QPointF hexToPixel(const Hexagon &hex) const;
};

#endif // HEXAGONGRID_H
