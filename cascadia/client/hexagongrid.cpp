#include "hexagongrid.h"
#include <cmath>

HexagonGrid::HexagonGrid(int rows, int cols, float hexagonSize)
    : rows(rows), cols(cols), hexagonSize(hexagonSize) {
    initializeHexagonVertices();
    initializeHexagons();
}

void HexagonGrid::initializeHexagonVertices() {
    hexagonVertices.clear();
    for (int i = 0; i < 6; ++i) {
        float angle = M_PI / 3.0 * i + M_PI / 6.0;
        float x = hexagonSize * cos(angle);
        float y = hexagonSize * sin(angle);
        hexagonVertices.append(QPointF(x, y));
    }
}

void HexagonGrid::initializeHexagons() {
    hexagons.resize(rows);
    for (int row = 0; row < rows; ++row) {
        hexagons[row].resize(cols);
    }
}

void HexagonGrid::drawGrid(QGraphicsScene *scene) {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            drawHexagon(row, col, scene);
        }
    }
}

void HexagonGrid::drawHexagon(int row, int col, QGraphicsScene *scene) {
    float yOffset = row * 1.5 * hexagonSize;
    float xOffset = col * sqrt(3) * hexagonSize;

    if (row % 2 == 1)
        xOffset += sqrt(3) / 2 * hexagonSize;

    QPolygonF polygon(hexagonVertices);
    polygon.translate(xOffset, yOffset);

    QGraphicsPolygonItem *polygonItem = scene->addPolygon(polygon, QPen(Qt::black), QBrush(QColor(255, 224, 189)));
    hexagons[row][col] = polygonItem;
}


