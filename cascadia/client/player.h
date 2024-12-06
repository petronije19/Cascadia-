#ifndef PLAYER_H
#define PLAYER_H
#include "hexagongrid.h"
#include <map>

class Player {
public:
    Player(int playerID, HexagonGrid grid, std::string playerName);

    int playerId() const;
    HexagonGrid hexagonGrid() const;
    std::string playerName() const;
    int pineconeNumber() const;
    void setPineconeNumber(int newPineconeNumber);
    bool pineconeButtonActivated() const;
    void setPineconeButtonActivated(bool newPineconeButtonActivated);
    int animalPoints() const;
    void setAnimalPoints(int newAnimalPoints);
    std::map<std::string, int> habitatScore() const;
    void setHabitatScore(const std::map<std::string, int> &newHabitatScore);
    bool myTurn() const;
    void setMyTurn(bool newMyTurn);

private:
    int m_playerId;
    HexagonGrid m_hexagonGrid;
    std::string m_playerName;
    int m_pineconeNumber;
    bool m_pineconeButtonActivated;
    int m_animalPoints;
    std::map<std::string, int>m_habitatScore;
    bool m_myTurn;
};

#endif // PLAYER_H
