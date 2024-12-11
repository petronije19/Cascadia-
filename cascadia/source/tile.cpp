#include "tile.h"
#include <numeric>
#include <string>

Tile::Tile() : m_tileNumber(0), m_rotation(0) {}

Tile::Tile(int tileNumber, const std::vector<std::string>& habitats, const std::vector<std::string>& animals, int rotation)
    : m_tileNumber(tileNumber), m_habitats(habitats), m_animals(animals), m_rotation(rotation) {}

int Tile::tileNumber() const {
    return m_tileNumber;
}

QVector<QString> Tile::habitats() const {
    QVector<QString> tmp;
    for(auto& str : m_habitats){
        tmp.append(QString::fromStdString(str));
    }
    return tmp;
}

QVector<QString> Tile::animals() const {
    QVector<QString> tmp;
    for(const auto& str : m_animals){
        tmp.append(QString::fromStdString(str));
    }
    return tmp;
}

int Tile::rotation() const {
    return m_rotation;
}

void Tile::setRotation(int rotation) {
    m_rotation = rotation;
}

void Tile::rotateClockwise() {
    m_rotation = (m_rotation + 60) % 360;
}

void Tile::rotateCounterClockwise() {
    m_rotation = (m_rotation - 60 + 360) % 360;
}


QString Tile::type() const {
    QString habitatList = QString::fromStdString(
        std::accumulate(m_habitats.begin(), m_habitats.end(), std::string(),
                        [](const std::string& a, const std::string& b) {
                            return a.empty() ? b : a + ", " + b;
                        })
    );

    QString animalList = QString::fromStdString(
        std::accumulate(m_animals.begin(), m_animals.end(), std::string(),
                        [](const std::string& a, const std::string& b) {
                            return a.empty() ? b : a + ", " + b;
                        })
    );

    return QString("Tile %1: Habitats [%2], Animals [%3], Rotation: %4")
            .arg(m_tileNumber)
            .arg(habitatList)
            .arg(animalList)
            .arg(m_rotation);
}
