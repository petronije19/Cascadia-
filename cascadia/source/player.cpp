#include "player.h"

#include "hexagongrid.h"
#include "scoring.h"

Player::Player() {}

Player::Player(QString playerName) : m_playerName(playerName)
{
    m_hexagonGrid             = new HexagonGrid(30, 30, 60);
    m_pineconeNumber          = 0;
    m_pineconeButtonActivated = false;
    m_myTurn                  = false;
}

Player::Player(int id, const QString &username, QVector<TileData> &centralTilesList)
    : m_playerId(id), m_playerName(username)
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

int Player::playerId() const
{
    return m_playerId;
}

HexagonGrid *Player::hexagonGrid() const
{
    return m_hexagonGrid;
}

QString Player::playerName() const
{
    return m_playerName;
}

int Player::pineconeNumber() const
{
    return m_pineconeNumber;
}

void Player::setPineconeNumber(int newPineconeNumber)
{
    m_pineconeNumber = newPineconeNumber;
}

bool Player::pineconeButtonActivated() const
{
    return m_pineconeButtonActivated;
}

void Player::setPineconeButtonActivated(bool newPineconeButtonActivated)
{
    m_pineconeButtonActivated = newPineconeButtonActivated;
}

std::map<QString, int> Player::animalPoints() const
{
    return m_animalPoints;
}

std::map<QString, int> Player::habitatScores() const
{
    return m_habitatScores;
}

bool Player::myTurn() const
{
    return m_myTurn;
}

void Player::setMyTurn(bool newMyTurn)
{
    m_myTurn = newMyTurn;
}

QVector<TileData> Player::getCentralTiles()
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

int Player::getPlayerId()
{
    return m_playerId;
}
