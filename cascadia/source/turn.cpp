#include "turn.h"

#include <QVariant>
#include <utility>

Turn::Turn() = default;

Turn::Turn(TileData *tileData, TileData *placedTokenTileData, const QString &placedToken,
           int playerId, TileData *newTile, QString newToken, int selectedTileIndex,
           int selectedTokenIndex, int pinecone)
    : placedTileData(tileData), placedTokenTileData(placedTokenTileData),
      newToken(std::move(newToken)), selectedTileIndex(selectedTileIndex),
      selectedTokenIndex(selectedTokenIndex), pinecone(pinecone)
{
}

Turn::Turn(const Turn &other)
    : placedTileData(other.placedTileData), placedTokenTileData(other.placedTokenTileData),
      placedToken(other.placedToken), playerId(other.playerId), newTile(other.newTile),
      newToken(other.newToken), selectedTileIndex(other.selectedTileIndex),
      selectedTokenIndex(other.selectedTokenIndex), pinecone(other.pinecone)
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

auto Turn::toVariant() const -> QVariant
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
    map.insert("pinecone", pinecone);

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
    pinecone           = map.value("pinecone").toInt();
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

void Turn::setPinecone(int newPinecone)
{
    pinecone = newPinecone;
}

auto Turn::getPlacedTileData() const -> TileData *
{
    return placedTileData;
}

auto Turn::getPlacedTokenTileData() const -> TileData *
{
    return placedTokenTileData;
}

auto Turn::getSelectedTileIndex() const -> int
{
    return selectedTileIndex;
}

auto Turn::getNewTile() const -> TileData *
{
    return newTile;
}

auto Turn::getPlayerId() const -> int
{
    return playerId;
}

auto Turn::getPlacedToken() const -> QString
{
    return placedToken;
}

auto Turn::getNewToken() const -> QString
{
    return newToken;
}

auto Turn::getSelectedTokenIndex() const -> int
{
    return selectedTokenIndex;
}

auto Turn::getPinecone() const -> int
{
    return pinecone;
}
