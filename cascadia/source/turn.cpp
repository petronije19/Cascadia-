#include "turn.h"
#include <QVariant>

Turn::Turn() {}

Turn::Turn(TileData *tileData, TileData *placedTokenTileData,
           const QString &placedToken, int playerId, TileData *newTile,
           const QString &newToken)
    : placedTileData(tileData), placedTokenTileData(placedTokenTileData),
    placedToken(placedToken), playerId(playerId), newTile(newTile), newToken(newToken){}

Turn::Turn(const Turn& other)
    : placedTileData(other.placedTileData), placedTokenTileData(other.placedTokenTileData),
    placedToken(other.placedToken), playerId(other.playerId), newTile(other.newTile), newToken(other.newToken){}

QVariant Turn::toVariant() const {

    QVariantMap map;
    map.insert("placedTileData", placedTileData->toVariant());
    map.insert("placedTokenTileData", placedTokenTileData->toVariant());
    map.insert("placedToken", placedToken);
    map.insert("playerId", playerId);
    map.insert("newTile", newTile->toVariant());
    map.insert("newToken", newToken);

    return map;
}

void Turn::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();
    placedTileData->fromVariant(map.value("placedTileData"));
    placedTokenTileData->fromVariant(map.value("placedTokenTileData"));
    placedToken = map.value("placedToken").toString();
    playerId = map.value("playerId").toInt();
    newTile->fromVariant(map.value("newTile"));
    newToken = map.value("newToken").toString();
}

void Turn::print() {
    qDebug() << "Turn::print: ";
    qDebug() << placedTileData->getAnimals();
    qDebug() << placedTokenTileData->getHabitats();
    qDebug() << placedToken;
    qDebug() << newToken;
}

void Turn::setPlacedTileData(TileData* newPlacedTileData) {
    if (newPlacedTileData) {
        placedTileData = newPlacedTileData;
    }
    else {
        qDebug() << "Tried to setPlacedTileData with nullptr!";
    }
}

void Turn::setPlacedTokenTileData(TileData* newPlacedTokenTileData) {
    if (newPlacedTokenTileData) {
        placedTokenTileData = newPlacedTokenTileData;
    }
    else {
        qDebug() << "Tried to setPlacedTokenTileData with nullptr!";
    }
}

void Turn::setPlacedToken(QString* newPlacedToken) {
    placedToken = *newPlacedToken;
}

void Turn::setPlayerId(int newPlayerId) {
    playerId = newPlayerId;
}

void Turn::setNewTile(TileData* newNewTile) {
    newTile = newNewTile;
}

void Turn::setNewToken(QString newNewToken) {
    newToken = newNewToken;
}

TileData *Turn::getPlacedTileData() const {
    return placedTileData;
}

TileData *Turn::getPlacedTokenTileData() const {
    return placedTokenTileData;
}

QString Turn::getPlacedToken() const {
    return placedToken;
}

int Turn::getPlayerId() const {
    return playerId;
}

TileData *Turn::getNewTile() const {
    return newTile;
}

QString Turn::getNewToken() const {
    return newToken;
}
