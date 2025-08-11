#include "tiledata.h"

TileData::TileData() = default;

TileData::TileData(int row, int col) : row(row), col(col)
{
    placedTile  = false;
    placedToken = "";
    rotation    = 0;
}

TileData::~TileData() = default;

auto TileData::getRow() const -> int
{
    return row;
}

auto TileData::getCol() const -> int
{
    return col;
}

auto TileData::getPlacedTile() const -> bool
{
    return placedTile;
}

void TileData::setPlacedTile(bool newPlacedTile)
{
    placedTile = newPlacedTile;
}

auto TileData::getIsValid() const -> bool
{
    return isValid;
}

void TileData::setIsValid(bool newIsValid)
{
    isValid = newIsValid;
    // if(newIsValid)
    // // qDebug() << "(" << row << ", " << col << ")";
}

auto TileData::getPlacedToken() const -> QString
{
    return placedToken;
}

void TileData::setPlacedToken(const QString &newPlacedToken)
{
    placedToken = newPlacedToken;
}

auto TileData::getAnimals() const -> QVector<QString>
{
    return animals;
}

void TileData::setAnimals(const QVector<QString> &newAnimals)
{
    animals = newAnimals;
}

auto TileData::getHabitats() const -> QVector<QString>
{
    return habitats;
}

void TileData::setHabitats(const QVector<QString> &newHabitats)
{
    habitats = newHabitats;
}

auto TileData::getRotation() const -> int
{
    return rotation;
}

void TileData::setRotation(int newRotation)
{
    rotation = newRotation;
}

auto TileData::getId() const -> int
{
    return id;
}

void TileData::setId(int newId)
{
    id = newId;
}

auto TileData::toVariant() const -> QVariant
{
    QVariantMap map; // za prosta polja

    map.insert("id", id); // id se pretvori u QVariant koji cuva int
    map.insert("row", row);
    map.insert("col", col);
    map.insert("placedTile", placedTile);
    map.insert("isValid", isValid);
    map.insert("placedToken", placedToken);
    map.insert("rotation", rotation);

    QVariantList listAnimals; // za slozene podatke
    for (const auto &animal : animals)
    {
        // za obican string:
        listAnimals.append(animal);

        // za korisnicki definisane tipove:
        // listAnimals.append(animal.toVariant());
    }
    map.insert("animals", listAnimals);

    QVariantList listHabitats;
    for (const auto &habitat : habitats)
    {
        listHabitats.append(habitat);
    }
    map.insert("habitats", listHabitats);

    // // qDebug() << "SER: TileData QVariantMap content: " << map;
    return map;
}

void TileData::fromVariant(const QVariant &variant)
{
    QVariantMap map = variant.toMap();
    // // qDebug() << "DESER: TileData QVariantMap content: " << map;

    id          = map.value("id").toInt();
    row         = map.value("row").toInt();
    col         = map.value("col").toInt();
    placedTile  = map.value("placedTile").toBool();
    isValid     = map.value("isValid").toBool();
    placedToken = map.value("placedToken").toString();
    rotation    = map.value("rotation").toInt();

    // za korisnicki definisane tipove, ali ovde je QString
    // qDeleteAll(animals);

    animals.clear();

    QVariantList listAnimals = map.value("animals").toList();
    // // qDebug() << (listAnimals.isEmpty()? "animals empty" : "ok");
    // // qDebug() << "Total animals loaded:" << listAnimals.size();
    animals.reserve(listAnimals.size());

    for (const QVariant &animal : listAnimals)
    {
        // da je korisnicki definisan:
        // auto animalString = new QString();
        // animalString->fromVariant(animal);
        // animals.push_back(animalString);

        // ali posto je string onda moze ovako
        // // qDebug() << "animals: " << animal.toString();
        animals.push_back(animal.toString());
    }

    habitats.clear();

    QVariantList listHabitats = map.value("habitats").toList();
    // // qDebug() << "Total habitats loaded:" << listHabitats.size();
    habitats.reserve(listHabitats.size());

    for (const QVariant &habitat : listHabitats)
    {
        // // qDebug() << "habitats :" << habitat;
        habitats.push_back(habitat.toString());
    }
}

void TileData::setIndex(int newIndex)
{
    index = newIndex;
}

auto TileData::getIndex() const -> int
{
    return index;
}
