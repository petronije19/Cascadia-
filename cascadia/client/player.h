#ifndef PLAYER_H
#define PLAYER_H
#include "hexagongrid.h"

class Player {
public:
    Player();

private:
    int m_playerId;
    HexagonGrid m_hexagonGrid;
    std::string m_playerName;
    int m_pineconeNumber;

};

#endif // PLAYER_H
