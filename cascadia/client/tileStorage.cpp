#include "tilestorage.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <stdexcept>
#include <QStringList>

TileStorage::TileStorage(const QString& jsonFilePath) {
    parseTilesFromJson(jsonFilePath);
}

void TileStorage::parseTilesFromJson(const QString& jsonFilePath) {
    QFile file(jsonFilePath);

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        throw std::runtime_error("Error: Could not open JSON file!");
    }

    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    file.close();

    if (!doc.isObject()) {
        throw std::runtime_error("Error: JSON file format is invalid!");
    }

    QJsonObject root = doc.object();

    QJsonArray allTilesArray = root.value("allTiles").toArray();
    for (const QJsonValue& tileValue : allTilesArray) {
        QJsonObject tileObj = tileValue.toObject();
        int tileNumber = tileObj.value("tileNum").toInt();
        QStringList habitats = tileObj.value("habitats").toVariant().toStringList();
        QStringList wildlife = tileObj.value("wildlife").toVariant().toStringList();
        int rotation = tileObj.value("rotation").toInt();

        Tile tile(tileNumber,
                  habitats.toVector().toStdVector(),
                  wildlife.toVector().toStdVector(),
                  rotation);
        m_allTiles.push_back(tile);
    }

    QJsonArray startingTilesArray = root.value("startingTiles").toArray();
    for (const QJsonValue& rowValue : startingTilesArray) {
        std::vector<Tile> row;
        QJsonArray rowArray = rowValue.toArray();
        for (const QJsonValue& tileValue : rowArray) {
            QJsonObject tileObj = tileValue.toObject();
            int tileNumber = tileObj.value("tileNum").toInt();
            QStringList habitats = tileObj.value("habitats").toVariant().toStringList();
            QStringList wildlife = tileObj.value("wildlife").toVariant().toStringList();
            int rotation = tileObj.value("rotation").toInt();

            Tile tile(tileNumber,
                      habitats.toVector().toStdVector(),
                      wildlife.toVector().toStdVector(),
                      rotation);
            row.push_back(tile);
        }
        m_startingTiles.push_back(row);
    }
}

const std::vector<Tile>& TileStorage::allTiles() const {
    return m_allTiles;
}

const std::vector<std::vector<Tile>>& TileStorage::startingTiles() const {
    return m_startingTiles;
}
