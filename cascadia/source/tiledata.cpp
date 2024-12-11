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

QString TileData::getPlacedToken() const
{
    return placedToken;
}

void TileData::setPlacedToken(const QString &newPlacedToken)
{
    placedToken = newPlacedToken;
}

QVector<QString> TileData::getAnimals() const
{
    return animals;
}

void TileData::setAnimals(const QVector<QString> &newAnimals)
{
    animals = newAnimals;
}

QVector<QString> TileData::getHabitats() const
{
    return habitats;
}

void TileData::setHabitats(const QVector<QString> &newHabitats)
{
    habitats = newHabitats;
}

int TileData::getRotation() const
{
    return rotation;
}

void TileData::setRotation(int newRotation)
{
    rotation = newRotation;
}

int TileData::getId() const
{
    return id;
}

void TileData::setId(int newId)
{
    id = newId;
}
