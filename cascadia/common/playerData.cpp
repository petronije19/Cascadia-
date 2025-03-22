#include "playerData.h"

PlayerData::PlayerData() {}

PlayerData::PlayerData(int id, const QString &name, const QVector<TileData> &tiles)
    : playerId(id), playerName(name), centralTiles(tiles) {}

int PlayerData::getPlayerId() const {
    return playerId;
}

const QString &PlayerData::getPlayerName() const {
    return playerName;
}

const QVector<TileData> &PlayerData::getCentralTiles() const {
    return centralTiles;
}

QVariant PlayerData::toVariant() const {

    QVariantMap map;
    map["playerId"] = playerId;
    map["playerName"] = playerName;

    QVariantList tilesList;
    for (const auto& tile : centralTiles) {
        tilesList.append(tile.toVariant());
    }
    map["centralTiles"] = tilesList;

    return map;
}

void PlayerData::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();
    playerId = map["playerId"].toInt();
    playerName = map["playerName"].toString();

    // qDeleteAll(centralTiles);
    centralTiles.clear();
    QVariantList centralTilesList = map["centralTiles"].toList();

    for (const QVariant& centralTile : centralTilesList) {
        // TileData* tileData = new TileData();
        // tileData->fromVariant(centralTile);
        // centralTiles.append(tileData);
        TileData tileData;
        tileData.fromVariant(centralTile);
        centralTiles.append(tileData);
    }
}
