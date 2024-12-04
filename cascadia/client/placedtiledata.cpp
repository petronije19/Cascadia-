#include "placedtiledata.h"

PlacedTileData::PlacedTileData(int row, int col)
    : row(row), col(col) {
    placedTile = false;
    placedToken = "";
    rotation = 0;
}

int PlacedTileData::getRow() const
{
    return row;
}

int PlacedTileData::getCol() const
{
    return col;
}

bool PlacedTileData::getPlacedTile() const
{
    return placedTile;
}

void PlacedTileData::setPlacedTile(bool newPlacedTile)
{
    placedTile = newPlacedTile;
}

bool PlacedTileData::getIsValid() const
{
    return isValid;
}

void PlacedTileData::setIsValid(bool newIsValid)
{
    isValid = newIsValid;
}
