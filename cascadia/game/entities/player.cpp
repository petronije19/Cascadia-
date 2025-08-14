#include "player.h"

#include <utility>

#include "hexagonGrid.h"
#include "scoring.h"

Player::Player() = default;

Player::Player(QString playerName) : m_playerName(std::move(playerName))
{
    m_hexagonGrid             = new HexagonGrid(30, 30, 60);
    m_pineconeNumber          = 0;
    m_pineconeButtonActivated = false;
    m_myTurn                  = false;
}

Player::Player(int id, QString username, QVector<TileData> &centralTilesList)
    : m_playerId(id), m_playerName(std::move(username))
{
    m_hexagonGrid             = new HexagonGrid(30, 30, 60);
    m_pineconeNumber          = 0;
    m_pineconeButtonActivated = false;
    m_myTurn                  = false;

    setCentralTiles(centralTilesList);
}

Player::Player(const Player &other)
    : m_playerName(other.m_playerName), m_hexagonGrid(new HexagonGrid(*other.m_hexagonGrid)),
      m_pineconeNumber(other.m_pineconeNumber),
      m_pineconeButtonActivated(other.m_pineconeButtonActivated), m_myTurn(other.m_myTurn)
{
}

Player::~Player()
{
    delete m_hexagonGrid;
    m_hexagonGrid = nullptr;
}

auto Player::playerId() const -> int
{
    return m_playerId;
}

auto Player::hexagonGrid() const -> HexagonGrid *
{
    return m_hexagonGrid;
}

auto Player::playerName() const -> QString
{
    return m_playerName;
}

auto Player::pineconeNumber() const -> int
{
    return m_pineconeNumber;
}

void Player::setPineconeNumber(int newPineconeNumber)
{
    m_pineconeNumber = newPineconeNumber;
}

auto Player::pineconeButtonActivated() const -> bool
{
    return m_pineconeButtonActivated;
}

void Player::setPineconeButtonActivated(bool newPineconeButtonActivated)
{
    m_pineconeButtonActivated = newPineconeButtonActivated;
}

auto Player::animalPoints() const -> std::map<QString, int>
{
    return m_animalPoints;
}

auto Player::habitatScores() const -> std::map<QString, int>
{
    return m_habitatScores;
}

auto Player::myTurn() const -> bool
{
    return m_myTurn;
}

void Player::setMyTurn(bool newMyTurn)
{
    m_myTurn = newMyTurn;
}

auto Player::getCentralTiles() -> QVector<TileData>
{
    QVector<TileData>            tiles;
    QVector<QVector<Hexagon *>>  playerTiles      = m_hexagonGrid->getTiles();
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};

    for (auto cp : centralPositions)
    {
        Hexagon *hexagon = playerTiles[cp.first][cp.second];
        if (hexagon)
        {
            TileData *tileData = hexagon->getTileData();
            if (tileData)
            {
                tiles.append(*tileData);
            }
        }
    }
    return tiles;
}

void Player::setCentralTiles(QVector<TileData> &centralTilesList)
{
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};
    QVector<QVector<Hexagon *>>  boardTiles       = m_hexagonGrid->getTiles();

    for (int i = 0; i < centralPositions.size(); ++i)
    {
        boardTiles[centralPositions[i].first][centralPositions[i].second]->setTileData(
            centralTilesList[i]);
    }
}

void Player::setHexagonGrid(HexagonGrid *newHexagonGrid)
{
    m_hexagonGrid = newHexagonGrid;
}

void Player::calculateScore()
{
    Scoring score(*this);
    m_animalPoints  = score.playerAnimalScore();
    m_habitatScores = score.playerHabitatScores();
}

void Player::setPlayerId(int newPlayerId)
{
    m_playerId = newPlayerId;
}

auto Player::getPlayerId() -> int
{
    return m_playerId;
}
