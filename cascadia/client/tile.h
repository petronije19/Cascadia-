#ifndef TILE_H
#define TILE_H

#include <QString>
#include <vector>
#include <string>

class Tile {
public:
    Tile();
    Tile(int tileNumber, const std::vector<std::string>& habitats, const std::vector<std::string>& animals, int rotation);

    int tileNumber() const;
    std::vector<std::string> habitats() const;
    std::vector<std::string> animals() const;
    int rotation() const;

    void setTileNumber(int tileNumber);
    void setHabitats(const std::vector<std::string>& habitats);
    void setAnimals(const std::vector<std::string>& animals);
    void setRotation(int rotation);

    void rotateClockwise();
    void rotateCounterClockwise();

    QString type() const;

private:
    int m_tileNumber;                  
    std::vector<std::string> m_habitats; 
    std::vector<std::string> m_animals;  
    int m_rotation;                     
};

#endif // TILE_H
