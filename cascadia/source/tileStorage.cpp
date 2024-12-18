#include "tileStorage.h"
#include <QFile>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <stdexcept>
#include <QDebug>
#include <QStringList>

TileStorage::TileStorage(const QString& jsonFilePath, const QString& parseType) {
    if(parseType == "allTiles"){
        parseAllTilesFromJson(jsonFilePath);
    }
    else{
        parseStartingTilesFromJson(jsonFilePath);
    }
}

void TileStorage::parseAllTilesFromJson(const QString& jsonFilePath) {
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
    // qDebug() << "All Tiles Array size:" << allTilesArray.size();
    for (const QJsonValue& tileValue : allTilesArray) {
        QJsonObject tileObj = tileValue.toObject();
        int tileNumber = tileObj.value("tileNum").toString().toInt();

        QStringList habitatsList = tileObj.value("habitats").toVariant().toStringList();
        std::vector<std::string> habitats;
        for (const QString& habitat : habitatsList) {
            habitats.push_back(habitat.toStdString());
        }

        QStringList wildlifeList = tileObj.value("wildlife").toVariant().toStringList();
        std::vector<std::string> wildlife;
        for (const QString& animal : wildlifeList) {
            wildlife.push_back(animal.toStdString());
        }

        int rotation = tileObj.value("rotation").toInt();

        Tile tile(tileNumber, habitats, wildlife, rotation);
        m_allTiles.push_back(tile);
    }

    // QJsonArray startingTilesArray = root.value("startingTiles").toArray();
    // for (const QJsonValue& rowValue : startingTilesArray) {
    //     std::vector<Tile> row;
    //     QJsonArray rowArray = rowValue.toArray();
    //     for (const QJsonValue& tileValue : rowArray) {
    //         QJsonObject tileObj = tileValue.toObject();
    //         int tileNumber = tileObj.value("tileNum").toInt();

    //         QStringList habitatsList = tileObj.value("habitats").toVariant().toStringList();
    //         std::vector<std::string> habitats;
    //         for (const QString& habitat : habitatsList) {
    //             habitats.push_back(habitat.toStdString());
    //         }

    //         QStringList wildlifeList = tileObj.value("wildlife").toVariant().toStringList();
    //         std::vector<std::string> wildlife;
    //         for (const QString& animal : wildlifeList) {
    //             wildlife.push_back(animal.toStdString());
    //         }

    //         int rotation = tileObj.value("rotation").toInt();

    //         Tile tile(tileNumber, habitats, wildlife, rotation);
    //         row.push_back(tile);
    //     }
    //     m_startingTiles.push_back(row);
    // }
}

void TileStorage::parseStartingTilesFromJson(const QString &jsonFilePath) {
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

    QJsonArray startingTilesArray = root.value("startingTiles").toArray();
    for (const QJsonValue& rowValue : startingTilesArray) {
        std::vector<Tile> row;
        QJsonArray rowArray = rowValue.toArray();
        for (const QJsonValue& tileValue : rowArray) {
            QJsonObject tileObj = tileValue.toObject();
            int tileNumber = tileObj.value("tileNum").toString().toInt();

            QStringList habitatsList = tileObj.value("habitats").toVariant().toStringList();
            std::vector<std::string> habitats;
            for (const QString& habitat : habitatsList) {
                habitats.push_back(habitat.toStdString());
            }

            QStringList wildlifeList = tileObj.value("wildlife").toVariant().toStringList();
            std::vector<std::string> wildlife;
            for (const QString& animal : wildlifeList) {
                wildlife.push_back(animal.toStdString());
            }

            int rotation = tileObj.value("rotation").toInt();

            Tile tile(tileNumber, habitats, wildlife, rotation);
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
