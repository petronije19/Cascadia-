#ifndef SETUPGAME_H
#define SETUPGAME_H

#include "tile.h"
#include "tileStorage.h"
#include <vector>
#include <string>
#include <map>

class SetupGame {
public:
    SetupGame(int numOfPlayers, std::vector<std::string>& playerNames);

    int numOfPlayers();
    std::vector<std::string> playerNames();
    std::map<std::string, int> tokenNumbers();
    std::vector<Tile> allTiles() const;
    std::vector<std::string> allTokens() const;
    std::vector<Tile> currentTiles() const;
    std::vector<std::string> currentTokens() const;

    std::vector<Tile> setupTiles(int numOfPlayers);
    std::vector<std::string> setupTokens();

    void shuffleTiles(std::vector<Tile>& data);
    static void shuffleTokens(std::vector<std::string>& allTokens);

    std::vector<Tile> setupCurrentTiles(std::vector<Tile>& allTiles);
    std::vector<std::string> setupCurrentTokens(std::vector<std::string>& allTokens);
    std::map<std::string, std::vector<Tile>> setupStartingTiles(int numOfPlayers, std::vector<std::string>& playerNames);

    bool checkIfAllTokensAreSame(std::vector<std::string>& tokens) const;
    //map<string, BoardData> generateBoardData();

private:
    int m_numOfPlayers;
    std::vector<std::string> m_playerNames;
    std::vector<Tile> m_allTiles;
    std::vector<std::string> m_allTokens;
    std::vector<Tile> m_currentTiles;
    std::vector<std::string> m_currentTokens;
    //std::map<std::string, int> m_gridLimits;
    //std::map<std::string, BoardData> m_generatedBoardData;
};

#endif // SETUPGAME_H
