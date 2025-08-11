#include "playerData.h"

#include <utility>

PlayerData::PlayerData() = default;

PlayerData::PlayerData(int id, QString name, const QVector<TileData> &tiles)
    : playerId(id), playerName(std::move(name)), centralTiles(tiles)
{
}

auto PlayerData::getPlayerId() const -> int
{
    return playerId;
}

auto PlayerData::getPlayerName() const -> const QString &
{
    return playerName;
}

auto PlayerData::getCentralTiles() const -> const QVector<TileData> &
{
    return centralTiles;
}

auto PlayerData::toVariant() const -> QVariant
{
    QVariantMap map;
    map["playerId"]   = playerId;
    map["playerName"] = playerName;

    QVariantList tilesList;
    for (const auto &tile : centralTiles)
    {
        tilesList.append(tile.toVariant());
    }
    map["centralTiles"] = tilesList;

    return map;
}

void PlayerData::fromVariant(const QVariant &variant)
{
    QVariantMap map = variant.toMap();
    playerId        = map["playerId"].toInt();
    playerName      = map["playerName"].toString();

    // qDeleteAll(centralTiles);
    centralTiles.clear();
    QVariantList centralTilesList = map["centralTiles"].toList();

    for (const QVariant &centralTile : centralTilesList)
    {
        TileData tileData;
        tileData.fromVariant(centralTile);
        centralTiles.append(tileData);
    }
}
