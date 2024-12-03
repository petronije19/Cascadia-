#ifndef SETUPGAME_H
#define SETUPGAME_H

#include "tile.h"
#include "tileStorage.h"
#include <vector>
#include <string>
#include <map>

class SetupGame {
public:
    SetupGame(//std::map<std::string, BoardData> m_generatedBoardData
        std::vector<Tile>& allTiles,
        std::vector<std::string>& allTokens,
        std::vector<Tile>& currentTiles,
        std::vector<std::string>& currentTokens);

    int numOfPlayers();
    std::vector<std::string> playerNames();
    std::map<std::string, int> tokenNumbers();
    std::vector<Tile> allTiles();
    std::vector<std::string> allTokens();
    std::vector<Tile> currentTiles();
    std::vector<std::string> currentTokens();

    void setupTiles(int numOfPlayers);
    void setupTokens();

    std::vector<Tile> shuffleTiles(std::vector<Tile> data);
    std::vector<std::string> shuffleTokens();

    void setupCurrentTile();
    void setupCurrentTokens();
    std::map<std::string, std::vector<Tile>> setupStartingTiles(int numOfPlayers);

    bool checkDuplicateTokens(std::vector<std::string>);
    //map<string, BoardData> generateBoardData();

private:
    int m_numOfPlayers;
    std::vector<std::string> m_playerNames;
    std::map<std::string, int> m_tokenNumbers;
    std::vector<Tile> m_allTiles;
    std::vector<std::string> m_allTokens;
    std::vector<Tile> m_currentTiles;
    std::vector<std::string> m_currentTokens;
    std::map<std::string, int> m_gridLimits;
    //std::map<std::string, BoardData> m_generatedBoardData;
};

#endif // SETUPGAME_H
