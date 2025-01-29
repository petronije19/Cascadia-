#include "turn.h"
#include <QVariant>

Turn::Turn(const TileData &tileData, const TileData &placedTokenTileData,
           const QString &placedToken, int playerId, const TileData &newTile,
           const QString &newToken)
    : placedTileData(tileData), placedTokenTileData(placedTokenTileData),
    placedToken(placedToken), playerId(playerId), newTile(newTile), newToken(newToken){}

QVariant Turn::toVariant() const {

    QVariantMap map;
    map.insert("placedTileData", placedTileData.toVariant());
    map.insert("placedTokenTileData", placedTokenTileData.toVariant());
    map.insert("placedToken", placedToken);
    map.insert("playerId", playerId);
    map.insert("newTile", newTile.toVariant());
    map.insert("newToken", newToken);

    return map;
}

void Turn::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();
    placedTileData.fromVariant(map.value("placedTileData"));
    placedTokenTileData.fromVariant(map.value("placedTokenTileData"));
    placedToken = map.value("placedToken").toString();
    playerId = map.value("playerId").toInt();
    newTile.fromVariant(map.value("newTile"));
    newToken = map.value("newToken").toString();
}

void Turn::print()
{
    qDebug() << "Turn::print: ";
    qDebug() << placedTileData.getAnimals();
    qDebug() << placedTokenTileData.getHabitats();
    qDebug() << placedToken;
    qDebug() << newToken;
}

void Turn::setPlacedTileData(const TileData* newPlacedTileData) {
    if (newPlacedTileData) {
        placedTileData = *newPlacedTileData;
    }
    else {
        qDebug() << "Tried to setPlacedTileData with nullptr!";
    }
}

void Turn::setPlacedTokenTileData(const TileData* newPlacedTokenTileData) {
    if (newPlacedTokenTileData) {
        placedTokenTileData = *newPlacedTokenTileData;
    }
    else {
        qDebug() << "Tried to setPlacedTokenTileData with nullptr!";
    }
}

void Turn::setPlacedToken(const QString* newPlacedToken) {
    placedToken = *newPlacedToken;
}

void Turn::setPlayerId(int newPlayerId) {
    playerId = newPlayerId;
}

void Turn::setNewTile(const TileData* newNewTile) {
    newTile = *newNewTile;
}

void Turn::setNewToken(const QString* newNewToken) {
    newToken = *newNewToken;
}
