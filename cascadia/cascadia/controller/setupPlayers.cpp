#include "setupPlayers.h"

#include <random>

#include "tileStorage.h"

SetupPlayers::SetupPlayers(QVector<Player *> &players, QObject *parent)
    : QObject(parent), m_playerOrder(players)
{
    m_numOfPlayers = m_playerOrder.size();
    setupPlayerOrder();
}

SetupPlayers::~SetupPlayers() = default;

void SetupPlayers::setupPlayerOrder()
{
    std::random_device rd;
    std::mt19937       rng(rd());
    std::shuffle(m_playerOrder.begin(), m_playerOrder.end(), rng);

    std::map<int, QVector<Tile>> allStartingTiles = setupStartingTiles();

    for (int i = 0; i < m_numOfPlayers; i++)
    {
        generateTileData(m_playerOrder[i], allStartingTiles[i]);
        m_playerOrder[i]->setPlayerId(i);
    }

    m_playerOrder[0]->setMyTurn(true);
}

auto SetupPlayers::setupStartingTiles() -> std::map<int, QVector<Tile>>
{
    TileStorage                  tileStorage("://resources/storage.json", "startingTiles");
    QVector<QVector<Tile>>       startingTiles = tileStorage.startingTiles();
    std::map<int, QVector<Tile>> selectedStartingTiles;

    QVector<int> numbers;
    int          numberOfStartingSets = 5;
    for (int i = 0; i < numberOfStartingSets; i++)
    {
        numbers.push_back(i);
    }

    std::random_device rd;
    std::mt19937       rng(rd());
    std::shuffle(numbers.begin(), numbers.end(), rng);

    for (int i = 0; i < m_numOfPlayers; ++i)
    {
        int index                = numbers[i];
        selectedStartingTiles[i] = startingTiles[index];
    }

    return selectedStartingTiles;
}

void SetupPlayers::generateTileData(Player *player, QVector<Tile> &startingTiles)
{
    QVector<QVector<Hexagon *>>  playerTiles      = player->hexagonGrid()->getTiles();
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};

    playerTiles[centralPositions[0].first][centralPositions[0].second]->setTileData(
        startingTiles[0].tileNumber(), true, false, "", startingTiles[0].animals(),
        startingTiles[0].habitats(), 0);

    playerTiles[centralPositions[1].first][centralPositions[1].second]->setTileData(
        startingTiles[1].tileNumber(), true, false, "", startingTiles[1].animals(),
        startingTiles[1].habitats(), startingTiles[1].rotation());

    playerTiles[centralPositions[2].first][centralPositions[2].second]->setTileData(
        startingTiles[2].tileNumber(), true, false, "", startingTiles[2].animals(),
        startingTiles[2].habitats(), startingTiles[2].rotation());
}

auto SetupPlayers::playerOrder() const -> QVector<Player *>
{
    return m_playerOrder;
}
