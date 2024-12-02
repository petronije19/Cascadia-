#include "setupGame.h"

SetupGame::SetupGame(std::vector<Tile>& allTiles, std::vector<std::string>& allTokens, std::vector<Tile>& currentTiles, std::vector<std::string>& currentTokens)
    : m_allTiles(allTiles), m_allTokens(allTokens), m_currentTiles(currentTiles), m_currentTokens(currentTokens){}

int SetupGame::numOfPlayers(){
    return m_numOfPlayers;
}

std::vector<std::string> SetupGame::playerNames(){
    return m_playerNames;
}

std::map<std::string, int> SetupGame::tokenNumbers(){
    std::map<std::string, int> mapToken;

    mapToken["bear"] = 20;
    mapToken["fox"] = 20;
    mapToken["salmon"] = 20;
    mapToken["eagle"] = 20;
    mapToken["deer"] = 20;

    return mapToken;
}

std::vector<Tile> SetupGame::allTiles(){
    return m_allTiles;
}

std::vector<std::string> SetupGame::allTokens(){
    return m_allTokens;
}

std::vector<Tile> SetupGame::currentTiles(){
    return m_currentTiles;
}
std::vector<std::string> SetupGame::currentTokens(){
    return m_currentTokens;
}

void SetupGame::setupTiles(int numOfPlayers){}
/*
 * uzmes info iz TileStorage::allTiles
 * pozoves shuffle
 * u zavisnosti od broja igraca izvuces plocice
 * za 1/2: 43, 3: 63, 4: 83
 * postavis u allTiles
*/
void SetupGame::setupTokens(){}
/*
 * uzmes info iz tokenNumbers
 * pozoves shuffle
 * postavis u allTokens
*/

std::vector<Tile> SetupGame::shuffleTiles(){}
/*
    n = data.length
    n number of times generate random number between 0 and data.length-1
    replace in data(using temp)
    n=n-1
*/

std::vector<std::string> SetupGame::shuffleTokens(){}
/*
    n = data.length
    n number of times generate random number between 0 and data.length-1
    replace in data(using temp)
    n=n-1
*/

void SetupGame::setupCurrentTile(){}
/*
 * izvuces 4 plocice iz allTiles
 * postavis u currentTiles
*/

void SetupGame::setupCurrentTokens(){}
/*
 * izvuces 4 tokena iz allTokens
 * sa checkDuplicateTokens proveris da li su sva 4 ista
 * ako jesu izvuces nove a stare vratis u allTokens
 * ako nisu postavis u currentTokens
*/

std::map<std::string, std::vector<Tile>> SetupGame::setupStartingTiles(int numOfPlayers){}
/*
 * procitas info iz StorageTiles::startingTiles
 * u zavisnosti od broja igraca izvuces toliko setova
 * prosledis funkciji generateBoardData
*/

bool SetupGame::checkDuplicateTokens(std::vector<std::string>){}
