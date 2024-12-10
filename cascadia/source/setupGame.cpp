#include "setupGame.h"
#include <ctime>
#include <stdexcept>
#include <QVector>
#include <random>
#include <QDebug>

SetupGame::SetupGame(int numOfPlayers, std::vector<std::string>& playerNames)
    : m_numOfPlayers(numOfPlayers), m_playerNames(playerNames) {
    m_allTiles = setupTiles(m_numOfPlayers);
    m_allTokens = setupTokens();
    m_currentTiles = setupCurrentTiles(m_allTiles);
    m_currentTokens = setupCurrentTokens(m_allTokens);
}

int SetupGame::numOfPlayers(){
    return m_numOfPlayers;
}

std::vector<std::string> SetupGame::playerNames(){
    return m_playerNames;
}

std::map<std::string, int> SetupGame::tokenNumbers(){
    std::map<std::string, int> mapToken;

    //change numbers to customize game
    mapToken["bear"] = 20;
    mapToken["fox"] = 20;
    mapToken["salmon"] = 20;
    mapToken["eagle"] = 20;
    mapToken["deer"] = 20;

    return mapToken;
}

std::vector<Tile> SetupGame::allTiles() const{
    return m_allTiles;
}

std::vector<std::string> SetupGame::allTokens() const{
    return m_allTokens;
}

std::vector<Tile> SetupGame::currentTiles() const{
    return m_currentTiles;
}
std::vector<std::string> SetupGame::currentTokens() const{
    return m_currentTokens;
}

std::vector<Tile> SetupGame::setupTiles(int numOfPlayers){
        TileStorage tileStorage("://resources/storage.json");

        std::vector<Tile> tiles = tileStorage.allTiles();

        if (tiles.empty()) {
            throw std::runtime_error("Error: No tiles loaded from storage!");
        }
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
        return selectedTiles;
}
/*
 * uzmes info iz TileStorage::allTiles
 * pozoves shuffle
 * u zavisnosti od broja igraca izvuces plocice
 * za 1/2: 43, 3: 63, 4: 83
 * postavis u allTiles
*/
std::vector<std::string> SetupGame::setupTokens(){
/*
 * uzmes info iz tokenNumbers
 * popunis m_allTokens
 * pozoves shuffleTokens
*/
    std::vector<std::string> allTokens;
    std::map<std::string, int> tokens = tokenNumbers();
    std::map<std::string, int>::iterator it = tokens.begin();
    while (it != tokens.end()){
        while (it->second != 0){
            allTokens.push_back(it->first);
            it->second--;
        }
        it++;
    }

    shuffleTokens(allTokens);

    return allTokens;
}

void SetupGame::shuffleTiles(std::vector<Tile>& data) {
    int n = data.size();
    std::srand(std::time(0));
    while (n > 1) {
        int randomIndex = std::rand() % n;
        --n;
        std::swap(data[n], data[randomIndex]);
    }
}
/*
    n = data.length
    n number of times generate random number between 0 and data.length-1
    replace in data(using temp)
    n=n-1
*/

void SetupGame::shuffleTokens(std::vector<std::string>& allTokens){
/*
    n = data.length
    n number of times generate random number between 0 and data.length-1
    replace in data(using temp)
    n=n-1
*/
    int n=allTokens.size();
    std::srand(std::time(0));

    while(n > 1){
        int randomIndex=std::rand() % n;
        --n;
        std::swap(allTokens[n], allTokens[randomIndex]);
    }
}

std::vector<Tile> SetupGame::setupCurrentTiles(std::vector<Tile>& allTiles){
/*
 * izvuces 4 plocice iz allTiles
 * postavis u currentTiles
*/


    std::vector<Tile>tmpTiles(allTiles.begin(), allTiles.begin()+4);

    allTiles.erase(allTiles.begin(), allTiles.begin()+4);

    return tmpTiles;
}

std::vector<std::string> SetupGame::setupCurrentTokens(std::vector<std::string>& allTokens){
    /*
 * izvuces 4 tokena iz allTokens
 * sa checkDuplicateTokens proveris da li su sva 4 ista
 * ako jesu izvuces nove a stare vratis u allTokens
 * ako nisu postavis u currentTokens
*/

    std::vector<std::string>tmpTokens(allTokens.begin(), allTokens.begin()+4);
    while(checkIfAllTokensAreSame(tmpTokens)){
        shuffleTokens(allTokens);
        tmpTokens.assign(allTokens.begin(), allTokens.begin()+4);
    }

    allTokens.erase(allTokens.begin(), allTokens.begin()+4);

    return tmpTokens;
}

std::map<std::string, std::vector<Tile> > SetupGame::setupStartingTiles(int numOfPlayers, std::vector<std::string> &playerNames){
    TileStorage tileStorage("resources/storage.json");
    std::vector<std::vector<Tile>> startingTiles = tileStorage.startingTiles();
    std::map<std::string, std::vector<Tile>> selectedStartingTiles;

    std::vector<int> numbers;
    int numberOfStartingSets = 5;
    for(int i = 0; i < numberOfStartingSets; i++){
        numbers.push_back(i);
    }

    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(numbers.begin(), numbers.end(), rng);

    QVector<int> randomIndexes(numbers.begin(), numbers.end());

    for (int i = 0; i < numOfPlayers; ++i) {
        int index = randomIndexes[i];
        selectedStartingTiles[playerNames[i]] = startingTiles[index];
    }

    return selectedStartingTiles;
}
/*
 * procitas info iz StorageTiles::startingTiles
 * u zavisnosti od broja igraca izvuces toliko setova
 * prosledis funkciji generateBoardData
*/

bool SetupGame::checkIfAllTokensAreSame(std::vector<std::string>& tokens) const{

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
