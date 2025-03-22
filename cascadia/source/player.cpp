#include "player.h"
#include "hexagongrid.h"
#include "scoring.h"

Player::Player(){}

Player::Player(QString playerName)
    : m_playerName(playerName) {
    m_hexagonGrid = new HexagonGrid(30, 30, 60);
    m_pineconeNumber = 0;
    m_pineconeButtonActivated = false;
    m_myTurn = false;
}

Player::Player(int id, const QString &username, QVector<TileData> &centralTilesList)
: m_playerId(id), m_playerName(username) {

    m_hexagonGrid = new HexagonGrid(30, 30, 60);
    m_pineconeNumber = 0;
    m_pineconeButtonActivated = false;
    m_myTurn = false;

    // TODO:
    // setCentralTiles(centralTilesList);
}

Player::Player(const Player& other)
    : m_playerName(other.m_playerName),
    m_hexagonGrid(other.m_hexagonGrid),
    m_pineconeNumber(other.m_pineconeNumber),
    m_pineconeButtonActivated(other.m_pineconeButtonActivated),
    m_myTurn(other.m_myTurn) {}

QVariant Player::toVariant() const {

    QVariantMap map;
    map.insert("m_playerId", m_playerId);
    map.insert("m_hexagonGrid", m_hexagonGrid->toVariant());
    map.insert("m_playerName", m_playerName);
    map.insert("m_pineconeNumber", m_pineconeNumber);
    map.insert("m_pineconeButtonActivated", m_pineconeButtonActivated);

    QVariantMap mapPoints;
    for(const auto& [key, value] : m_animalPoints) {
        mapPoints.insert(key, value);
    }
    map.insert("m_animalPoints", mapPoints);

    QVariantMap mapScores;
    for(const auto& [key, value] : m_habitatScores) {
        mapScores.insert(key, value);
    }
    map.insert("m_habitatScores", mapScores);

    map.insert("m_myTurn", m_myTurn);

    return map;
}

void Player::fromVariant(const QVariant &variant) {

    QVariantMap map = variant.toMap();
    qDebug() << "Player::fromVariant" << map;

    m_playerId = map.value("m_playerId", 1).toInt();

    m_hexagonGrid = new HexagonGrid();
    m_hexagonGrid->fromVariant(map.value("m_hexagonGrid"));
    m_playerName = map.value("m_playerName").toString();
    m_pineconeNumber = map.value("m_pineconeNumber", 0).toInt();
    m_pineconeButtonActivated = map.value("m_pineconeButtonActivated", false).toBool();

    // QMap ne podrzava destrukturiranje auto& [key, value].
    // vec samo std::map<QString, QVariant>

    m_animalPoints.clear();
    QVariantMap mapPoints = map.value("m_animalPoints").toMap();
    for (auto it = mapPoints.begin(); it != mapPoints.end(); ++it) {
        m_animalPoints.insert(std::make_pair(it.key(), it.value().toInt()));
    }

    m_habitatScores.clear();
    QVariantMap mapScores = map.value("m_habitatScores").toMap();
    for (auto it = mapScores.begin(); it != mapScores.end(); ++it) {
        m_habitatScores.insert(std::make_pair(it.key(), it.value().toInt()));
    }

    m_myTurn = map.value("m_playerId").toInt();
}

void Player::print() {
    qDebug() << "Player::print: ";
    qDebug() << m_playerId;
    qDebug() << m_playerName;
}

int Player::playerId() const {
    return m_playerId;
}

HexagonGrid* Player::hexagonGrid() const {
    return m_hexagonGrid;
}

QString Player::playerName() const {
    return m_playerName;
}

int Player::pineconeNumber() const {
    return m_pineconeNumber;
}

void Player::setPineconeNumber(int newPineconeNumber) {
    m_pineconeNumber = newPineconeNumber;
}

bool Player::pineconeButtonActivated() const {
    return m_pineconeButtonActivated;
}

void Player::setPineconeButtonActivated(bool newPineconeButtonActivated) {
    m_pineconeButtonActivated = newPineconeButtonActivated;
}

std::map<QString, int> Player::animalPoints() const {
    return m_animalPoints;
}

std::map<QString, int> Player::habitatScores() const {
    return m_habitatScores;
}

bool Player::myTurn() const {
    return m_myTurn;
}

void Player::setMyTurn(bool newMyTurn) {
    m_myTurn = newMyTurn;
}

QVector<TileData> Player::getCentralTiles() {

    QVector<TileData> tiles;
    QVector<QVector<Hexagon *>> playerTiles = m_hexagonGrid->getBoardTiles();
    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};

    for(auto cp : centralPositions) {
        Hexagon* hexagon = playerTiles[cp.first][cp.second];
        if (hexagon) {
            TileData* tileData = hexagon->getTileData();
            if (tileData) {
                tiles.append(*tileData);
            }
        }
    }
    return tiles;
}

void Player::setCentralTiles(QVector<TileData> &centralTilesList) {

    QVector<std::pair<int, int>> centralPositions = {{11, 9}, {12, 9}, {12, 10}};
    QVector<QVector<Hexagon*>> boardTiles = m_hexagonGrid->getBoardTiles();

    for (int i = 0; i < centralPositions.size(); ++i) {
        boardTiles[centralPositions[i].first][centralPositions[i].second]->setTileData(centralTilesList[i]);
    }
}

void Player::setHexagonGrid(HexagonGrid *newHexagonGrid) {
    m_hexagonGrid = newHexagonGrid;
}

void Player::calculateScore() {

    Scoring score(*this);
    m_animalPoints = score.playerAnimalScore();
    m_habitatScores = score.playerHabitatScores();
}

void Player::setPlayerId(int newPlayerId) {
    m_playerId = newPlayerId;
}

int Player::getPlayerId() {
    return m_playerId;
}

