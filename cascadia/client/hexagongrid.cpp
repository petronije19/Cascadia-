#include "hexagongrid.h"
#include <cmath>

HexagonGrid::HexagonGrid(int rows, int cols, float hexSize)
    : rows(rows), cols(cols), hexSize(hexSize) {

    initializeHexagons();
}

void HexagonGrid::initializeHexagons() {
    hexagons.resize(rows);
    for (int row = 0; row < rows; ++row) {
        hexagons[row].resize(cols);
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            hexagons[row][col] = new Hexagon(true, hexSize);
        }
    }
}

void HexagonGrid::drawGrid(QGraphicsScene *scene) {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            hexagons[row][col]->drawHexagon(row, col, scene);
        }
    }
}




