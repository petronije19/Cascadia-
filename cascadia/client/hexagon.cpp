#include "hexagon.h"
#include <cmath>

Hexagon::Hexagon(bool rotation, float hexagonSize)
    : rotation(rotation), hexagonSize(hexagonSize) {

    hexagonVertices.clear();
    for (int i = 0; i < 6; ++i) {
        float angle = M_PI / 3.0 * i;
        if (rotation) {
            angle +=  M_PI / 6.0;
        }
        float x = hexagonSize * cos(angle);
        float y = hexagonSize * sin(angle);
        hexagonVertices.append(QPointF(x, y));
    }
}

void Hexagon::drawHexagon(int row, int col, QGraphicsScene *scene) {
    float yOffset = row * 1.5 * hexagonSize;
    float xOffset = col * sqrt(3) * hexagonSize;

    if (row % 2 == 1)
        xOffset += sqrt(3) / 2 * hexagonSize;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset, yOffset);

    polygonItem = scene->addPolygon(polygon, QPen(Qt::black), QBrush(QColor(255, 224, 189)));
}

void Hexagon::drawHexagonView(int row, int col, QGraphicsScene *scene) {
    float yOffset = row * 1.5 * hexagonSize;
    float xOffset = col * sqrt(3) * hexagonSize;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset, yOffset);

    polygonItem = scene->addPolygon(polygon, QPen(Qt::black), QBrush(QColor(255, 224, 189)));
}
