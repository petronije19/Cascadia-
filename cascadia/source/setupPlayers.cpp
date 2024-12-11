#include "setupPlayers.h"
#include "tiledata.h"
#include <vector>
#include <random>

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

    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(numbers.begin(), numbers.end(), rng);

    QVector<int> indexOrder(numbers.begin(), numbers.end());
    std::map<int, std::vector<Tile>> allStartingTiles = setupStartingTiles();

    for(int i = 0; i < m_numOfPlayers; i++){
        int index = indexOrder[i];
        Player* player = new Player(i+1, playerNames[index]);
        //popravi kasnije kad se zamene svi std::vector sa QVector
        std::vector tmp = allStartingTiles[i];
        QVector<Tile> startingTiles(tmp.begin(), tmp.end());
        generateTileData(player, startingTiles);
        m_playerOrder.push_back(player);
    }
}

std::map<int, std::vector<Tile>> SetupPlayers::setupStartingTiles(){
    TileStorage tileStorage("://resources/storage.json", "startingTiles");
    std::vector<std::vector<Tile>> startingTiles = tileStorage.startingTiles();
    std::map<int, std::vector<Tile>> selectedStartingTiles;

    QVector<int> numbers;
    int numberOfStartingSets = 5;
    for(int i = 0; i < numberOfStartingSets; i++){
        numbers.push_back(i);
    }

    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(numbers.begin(), numbers.end(), rng);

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
void SetupPlayers::generateTileData(Player* player, QVector<Tile>& startingTiles) {

    QVector<QVector<Hexagon *>> playerTiles = player->hexagonGrid()->getBoardTiles();
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};

    qDebug() << &playerTiles[centralPositions[0].first][centralPositions[0].second];

    playerTiles[centralPositions[0].first][centralPositions[0].second]->setTileData(startingTiles[0].tileNumber(),
        true, false, "", startingTiles[0].animals(), startingTiles[0].habitats(), 0);

    playerTiles[centralPositions[1].first][centralPositions[1].second]->setTileData(startingTiles[1].tileNumber(),
        true, false, "", startingTiles[1].animals(), startingTiles[1].habitats(), startingTiles[1].rotation());

    playerTiles[centralPositions[2].first][centralPositions[2].second]->setTileData(startingTiles[2].tileNumber(),
        true, false, "", startingTiles[2].animals(), startingTiles[2].habitats(), startingTiles[2].rotation());

}

QVector<Player*> SetupPlayers::playerOrder() const
{
    return m_playerOrder;
}
