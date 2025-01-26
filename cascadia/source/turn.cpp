#include "turn.h"
#include <QVariant>

Turn::Turn(const TileData &tileData, const TileData &placedTokenTileData,
           const QString &placedToken, int playerId, const TileData &newTile,
           const QString &newToken)
    : placedTileData(tileData), placedTokenTileData(placedTokenTileData),
    placedToken(placedToken), playerId(playerId), newTile(newTile), newToken(newToken){}

QVariant Turn::toVariant() const {

    QVariantMap map;
    // TODO: napraviti serijalizaciju svih potrebih klasa
    // map["placedTileData"] = placedTileData.toVariant();
    return map;
}

void Turn::fromVariant(const QVariant &variant) {

    //TODO: obrati paznju na brisanje i curenje memorije

    QVariantMap map = variant.toMap();
    // TODO: napraviti serijalizaciju svih potrebih klasa
    // placedTileData.fromVariant(map["placedTileData"]);
}
