#include "placedtiledata.h"

PlacedTileData::PlacedTileData(int row, int col)
    : row(row), col(col) {
    placedTile = false;
    placedToken = "";
    rotation = 0;
}
