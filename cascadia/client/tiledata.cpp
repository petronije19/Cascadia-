#include "tiledata.h"

TileData::TileData(int row, int col)
    : row(row), col(col) {
    placedTile = false;
    placedToken = "";
    rotation = 0;
}

int TileData::getRow() const
{
    return row;
}

int TileData::getCol() const
{
    return col;
}

bool TileData::getPlacedTile() const
{
    return placedTile;
}

void TileData::setPlacedTile(bool newPlacedTile)
{
    placedTile = newPlacedTile;
}

bool TileData::getIsValid() const
{
    return isValid;
}

void TileData::setIsValid(bool newIsValid)
{
    isValid = newIsValid;
}
