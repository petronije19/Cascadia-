#include "hexagongrid.h"
#include <cmath>

HexagonGrid::HexagonGrid(int rows, int cols, float hexSize)
    : rows(rows), cols(cols), hexSize(hexSize) {

    initializeHexagons();
}

HexagonGrid::~HexagonGrid() {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            delete boardTiles[row][col];
        }
    }
}

void HexagonGrid::initializeHexagons() {
    boardTiles.resize(rows);
    for (int row = 0; row < rows; ++row) {
        boardTiles[row].resize(cols);
    }

    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            boardTiles[row][col] = new Hexagon(true, hexSize, row, col);
        }
    }
}

void HexagonGrid::drawGrid(QGraphicsScene *scene) {
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            boardTiles[row][col]->drawHexagon(row, col, scene);
        }
    }
}
