#include "setupGame.h"
#include <ctime>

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

void SetupGame::setupTiles(int numOfPlayers){
        TileStorage tileStorage("resources/storage.json");

        std::vector<Tile> tiles = tileStorage.allTiles();

        shuffleTiles(tiles);

        int tilesToDraw = 0;
        switch (numOfPlayers) {
        case 1:
        case 2:
            tilesToDraw = 43;
            break;
        case 3:
            tilesToDraw = 63;
            break;
        case 4:
            tilesToDraw = 83;
            break;
        default:
            throw std::invalid_argument("Invalid number of players!");
        }

        if (tilesToDraw > static_cast<int>(tiles.size())) {
            throw std::runtime_error("Error: Not enough tiles available!");
        }

        std::vector<Tile> selectedTiles(tiles.begin(), tiles.begin() + tilesToDraw);
}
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

std::vector<Tile> SetupGame::shuffleTiles(std::vector<Tile> data) {
    int n = data.size();
    std::srand(std::time(0));
    while (n > 1) {
        int randomIndex = std::rand() % n;
        --n;
        std::swap(data[n], data[randomIndex]);
    }

    return data;
}
/*
    n = data.length
    n number of times generate random number between 0 and data.length-1
    replace in data(using temp)
    n=n-1
*/

void SetupGame::shuffleTokens(){
/*
    n = data.length
    n number of times generate random number between 0 and data.length-1
    replace in data(using temp)
    n=n-1
*/
    int n=m_allTokens.size();
    std::srand(std::time(0));

    while(n > 1){
        int randomIndex=std::rand() % n;
        --n;
        std::swap(m_allTokens[n], m_allTokens[randomIndex]);
    }
}

void SetupGame::setupCurrentTile(){
/*
 * izvuces 4 plocice iz allTiles
 * postavis u currentTiles
*/


    m_currentTiles.assign(m_allTiles.begin(), m_allTiles.begin()+4);

    m_allTiles.erase(m_allTiles.begin(), m_allTiles.begin()+4);

}

void SetupGame::setupCurrentTokens(){
    /*
 * izvuces 4 tokena iz allTokens
 * sa checkDuplicateTokens proveris da li su sva 4 ista
 * ako jesu izvuces nove a stare vratis u allTokens
 * ako nisu postavis u currentTokens
*/

    std::vector<std::string>tmpTokens(m_allTokens.begin(), m_allTokens.begin()+4);
    while(checkDuplicateTokens(tmpTokens)){
        shuffleTokens();
        tmpTokens.assign(m_allTokens.begin(), m_allTokens.begin()+4);
    }

    m_currentTokens=tmpTokens;

    m_allTokens.erase(m_allTokens.begin(), m_allTokens.begin()+4);

}

std::map<std::string, std::vector<Tile>> SetupGame::setupStartingTiles(int numOfPlayers){}
/*
 * procitas info iz StorageTiles::startingTiles
 * u zavisnosti od broja igraca izvuces toliko setova
 * prosledis funkciji generateBoardData
*/

bool SetupGame::checkDuplicateTokens(std::vector<std::string> tokens){


    if(tokens.empty()){
        return false;
    }

    const std::string& firstToken=tokens[0];

    for(const auto& token : tokens){
        if(token != firstToken){
            return false;
        }
    }

    return true;


}
