#include "setupPlayers.h"
#include "tileStorage.h"
#include <vector>
#include <random>

SetupPlayers::SetupPlayers(QVector<Player*> &players)
    : m_playerOrder(players) {

    m_numOfPlayers = m_playerOrder.size();
    setupPlayerOrder(players);
}

void SetupPlayers::setupPlayerOrder(QVector<Player*> &players) {

    std::random_device rd;
    std::mt19937 rng(rd());
    std::shuffle(players.begin(), players.end(), rng);

    std::map<int, std::vector<Tile>> allStartingTiles = setupStartingTiles();

    for(int i = 0; i < m_numOfPlayers; i++) {
        std::vector tmp = allStartingTiles[i];
        QVector<Tile> startingTiles(tmp.begin(), tmp.end());
        generateTileData(players[i], startingTiles);
        players[i]->setPlayerId(i);
    }
}

std::map<int, std::vector<Tile>> SetupPlayers::setupStartingTiles() {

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

void SetupPlayers::generateTileData(Player* player, QVector<Tile>& startingTiles) {

    QVector<QVector<Hexagon *>> playerTiles = player->hexagonGrid()->getBoardTiles();
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};

    playerTiles[centralPositions[0].first][centralPositions[0].second]->setTileData(startingTiles[0].tileNumber(),
        true, false, "", startingTiles[0].animals(), startingTiles[0].habitats(), 0);

    playerTiles[centralPositions[1].first][centralPositions[1].second]->setTileData(startingTiles[1].tileNumber(),
        true, false, "", startingTiles[1].animals(), startingTiles[1].habitats(), startingTiles[1].rotation());

    playerTiles[centralPositions[2].first][centralPositions[2].second]->setTileData(startingTiles[2].tileNumber(),
        true, false, "", startingTiles[2].animals(), startingTiles[2].habitats(), startingTiles[2].rotation());
}

QVector<Player*> SetupPlayers::playerOrder() const {
    return m_playerOrder;
}
