#include "tile.h"

#include <numeric>

Tile::Tile() : m_tileNumber(0), m_rotation(0) {}

Tile::Tile(int tileNumber, const QVector<QString> &habitats, const QVector<QString> &animals,
           int rotation)
    : m_tileNumber(tileNumber), m_habitats(habitats), m_animals(animals), m_rotation(rotation)
{
}

Tile::~Tile() = default;

auto Tile::tileNumber() const -> int
{
    return m_tileNumber;
}

auto Tile::habitats() const -> QVector<QString>
{
    QVector<QString> tmp;
    for (auto &str : m_habitats)
    {
        tmp.append(str);
    }
    return tmp;
}

auto Tile::animals() const -> QVector<QString>
{
    QVector<QString> tmp;
    for (const auto &str : m_animals)
    {
        tmp.append(str);
    }
    return tmp;
}

auto Tile::rotation() const -> int
{
    return m_rotation;
}

void Tile::setRotation(int rotation)
{
    m_rotation = rotation;
}

void Tile::rotateClockwise()
{
    m_rotation = (m_rotation + 60) % 360;
}

void Tile::rotateCounterClockwise()
{
    m_rotation = (m_rotation - 60 + 360) % 360;
}

auto Tile::type() const -> QString
{
    QString habitatList = std::accumulate(m_habitats.begin(), m_habitats.end(), QString(),
                                          [](const QString &a, const QString &b)
                                          { return a.isEmpty() ? b : a + ", " + b; });

    QString animalList = std::accumulate(m_animals.begin(), m_animals.end(), QString(),
                                         [](const QString &a, const QString &b)
                                         { return a.isEmpty() ? b : a + ", " + b; });

    return QString("Tile %1: Habitats [%2], Animals [%3], Rotation: %4")
        .arg(m_tileNumber)
        .arg(habitatList, animalList, QString::number(m_rotation));
}

auto Tile::toVariant() const -> QVariant
{
    QVariantMap map;
    map.insert("m_tileNumber", m_tileNumber);

    QVariantList listHabitats;
    for (const auto &habitat : m_habitats)
    {
        listHabitats.append(habitat);
    }
    map.insert("m_habitats", listHabitats);

    QVariantList listAnimals;
    for (const auto &animal : m_animals)
    {
        listAnimals.append(animal);
    }
    map.insert("m_animals", listAnimals);

    map.insert("m_rotation", m_rotation);

    return map;
}

void Tile::fromVariant(const QVariant &variant)
{
    QVariantMap map = variant.toMap();

    m_tileNumber = map.value("m_tileNumber").toInt();

    m_habitats.clear();
    const auto listHabitats = map.value("m_habitats").toList();
    for (const QVariant &variant : listHabitats)
        m_habitats.push_back(variant.toString());

    m_animals.clear();
    const auto listAnimals = map.value("m_animals").toList();
    for (const QVariant &variant : listAnimals)
        m_animals.push_back(variant.toString());
}
