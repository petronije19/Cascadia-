#include "setupPlayers.h"
#include "tiledata.h"
#include <vector>

SetupPlayers::SetupPlayers(QVector<QString> &playerNames)
    : m_playerNames(playerNames){

    m_numOfPlayers = m_playerNames.size();
    setupPlayerOrder(playerNames);
}

void SetupPlayers::setupPlayerOrder(QVector<QString> &playerNames) {
    std::vector<int> numbers;
    for(int i = 0; i < m_numOfPlayers; i++){
        numbers.push_back(i);
    }

    std::srand(std::time(0));
    std::random_shuffle(numbers.begin(), numbers.end());

    QVector<int> indexOrder(numbers.begin(), numbers.end());
    std::map<int, std::vector<Tile>> allStartingTiles = setupStartingTiles();

    for(int i = 0; i < m_numOfPlayers; i++){
        int index = indexOrder[i];
        Player* player = new Player(i+1, playerNames[index]);
        //popravi kasnije kad se zamene svi std::vector sa QVector
        std::vector tmp= allStartingTiles[i];
        QVector startingTiles(tmp.begin(), tmp.end());
        generateTileData(player, startingTiles);
        m_playerOrder.push_back(player);
    }
}

std::map<int, std::vector<Tile>> SetupPlayers::setupStartingTiles(){
    TileStorage tileStorage("://resources/storage.json");
    std::vector<std::vector<Tile>> startingTiles = tileStorage.startingTiles();
    std::map<int, std::vector<Tile>> selectedStartingTiles;

    QVector<int> numbers;
    int numberOfStartingSets = 5;
    for(int i = 0; i < numberOfStartingSets; i++){
        numbers.push_back(i);
    }

    std::srand(std::time(0));
    std::random_shuffle(numbers.begin(), numbers.end());

    for (int i = 0; i < m_numOfPlayers; ++i) {
        int index = numbers[i];
        selectedStartingTiles[i] = startingTiles[index];
    }

    return selectedStartingTiles;
}
/*
 * procitas info iz StorageTiles::startingTiles
 * u zavisnosti od broja igraca izvuces toliko setova
 * prosledis funkciji generateBoardData
*/
void SetupPlayers::generateTileData(Player* player, QVector<Tile>& startingTiles){

    QVector<QVector<Hexagon *>> playerTiles = player->hexagonGrid()->getBoardTiles();
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};

    for(auto& vecHex : playerTiles){
        for(auto* hex : vecHex){
            TileData* tile = hex->getTileData();
            if(tile->getRow() == centralPositions[0].first and tile->getCol() == centralPositions[0].second){
                tile->setPlacedTile(true);
                tile->setIsValid(false);
                tile->setHabitats(startingTiles[0].habitats());
                tile->setAnimals(startingTiles[0].animals());
            }
            else if(tile->getRow() == centralPositions[2].first and tile->getCol() == centralPositions[2].second){
                tile->setPlacedTile(true);
                tile->setIsValid(false);
                tile->setHabitats(startingTiles[1].habitats());
                tile->setAnimals(startingTiles[1].animals());
                tile->setRotation(startingTiles[1].rotation());
            }
            else if(tile->getRow() == centralPositions[1].first and tile->getCol() == centralPositions[1].second){
                tile->setPlacedTile(true);
                tile->setIsValid(false);
                tile->setHabitats(startingTiles[2].habitats());
                tile->setAnimals(startingTiles[2].animals());
                tile->setRotation(startingTiles[2].rotation());
            }
        }
    }
}

QVector<Player*> SetupPlayers::playerOrder() const
{
    return m_playerOrder;
}





