#include "turn.h"

#include <QVariant>

Turn::Turn() {}

Turn::Turn(TileData *tileData, TileData *placedTokenTileData, const QString &placedToken,
           int playerId, TileData *newTile, const QString &newToken, int selectedTileIndex,
           int selectedTokenIndex)
    : placedTileData(tileData), placedTokenTileData(placedTokenTileData), newToken(newToken),
      selectedTileIndex(selectedTileIndex), selectedTokenIndex(selectedTokenIndex)
{
}

Turn::Turn(const Turn &other)
    : placedTileData(other.placedTileData), placedTokenTileData(other.placedTokenTileData),
      placedToken(other.placedToken), playerId(other.playerId), newTile(other.newTile),
      newToken(other.newToken), selectedTileIndex(other.selectedTileIndex),
      selectedTokenIndex(other.selectedTokenIndex)
{
}

Turn::~Turn()
{
    if (ownsData)
    {
        if (placedTileData)
        {
            delete placedTileData;
            placedTileData = nullptr;
        }
        if (placedTokenTileData)
        {
            delete placedTokenTileData;
            placedTokenTileData = nullptr;
        }
        if (newTile)
        {
            delete newTile;
            newTile = nullptr;
        }
    }
}

QVariant Turn::toVariant() const
{
    QVariantMap map;
    map.insert("placedTileData", placedTileData->toVariant());
    map.insert("placedTokenTileData", placedTokenTileData->toVariant());
    map.insert("selectedTileIndex", selectedTileIndex);
    map.insert("newTile", newTile->toVariant());
    map.insert("playerId", playerId);
    map.insert("placedToken", placedToken);
    map.insert("newToken", newToken);
    map.insert("selectedTokenIndex", selectedTokenIndex);

    return map;
}

void Turn::fromVariant(const QVariant &variant)
{
    ownsData = true;

    QVariantMap map = variant.toMap();
    // qDebug() << "Turn::fromVariant: ";

    placedTileData = new TileData();
    placedTileData->fromVariant(map.value("placedTileData"));

    placedTokenTileData = new TileData();
    placedTokenTileData->fromVariant(map.value("placedTokenTileData"));

    selectedTileIndex = map.value("selectedTileIndex").toInt();

    newTile = new TileData();
    newTile->fromVariant(map.value("newTile"));

    playerId           = map.value("playerId").toInt();
    placedToken        = map.value("placedToken").toString();
    newToken           = map.value("newToken").toString();
    selectedTokenIndex = map.value("selectedTokenIndex").toInt();
}

void Turn::print()
{
    // qDebug() << "Turn::print: ";
    // qDebug() << placedTileData->getAnimals();
    // qDebug() << placedTokenTileData->getHabitats();
    // qDebug() << placedToken;
    // qDebug() << newToken;
}

void Turn::setPlacedTileData(TileData *newPlacedTileData)
{
    if (newPlacedTileData)
    {
        placedTileData = newPlacedTileData;
    }
    else
    {
        // qDebug() << "Tried to setPlacedTileData with nullptr!";
    }
}

void Turn::setPlacedTokenTileData(TileData *newPlacedTokenTileData)
{
    if (newPlacedTokenTileData)
    {
        placedTokenTileData = newPlacedTokenTileData;
    }
    else
    {
        // qDebug() << "Tried to setPlacedTokenTileData with nullptr!";
    }
}

void Turn::setSelectedTileIndex(int newSelectedTileIndex)
{
    selectedTileIndex = newSelectedTileIndex;
}

void Turn::setNewTile(TileData *newNewTile)
{
    newTile = newNewTile;
}

void Turn::setPlayerId(int newPlayerId)
{
    playerId = newPlayerId;
}

void Turn::setPlacedToken(QString newPlacedToken)
{
    placedToken = newPlacedToken;
}

void Turn::setNewToken(QString newNewToken)
{
    newToken = newNewToken;
}

void Turn::setSelectedTokenIndex(int newSelectedTokenIndex)
{
    selectedTokenIndex = newSelectedTokenIndex;
}

TileData *Turn::getPlacedTileData() const
{
    return placedTileData;
}

TileData *Turn::getPlacedTokenTileData() const
{
    return placedTokenTileData;
}

int Turn::getSelectedTileIndex() const
{
    return selectedTileIndex;
}

TileData *Turn::getNewTile() const
{
    return newTile;
}

int Turn::getPlayerId() const
{
    return playerId;
}

QString Turn::getPlacedToken() const
{
    return placedToken;
}

QString Turn::getNewToken() const
{
    return newToken;
}

int Turn::getSelectedTokenIndex() const
{
    return selectedTokenIndex;
}
