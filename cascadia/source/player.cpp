#include "player.h"
#include "hexagongrid.h"
#include "scoring.h"

Player::Player(){}

Player::Player(int playerID, QString playerName)
    : m_playerId(playerID), m_playerName(playerName)
{
    m_hexagonGrid = new HexagonGrid(30, 30, 60);
    m_pineconeNumber = 0;
    m_pineconeButtonActivated = false;
    m_myTurn = false;
}

int Player::playerId() const{
    return m_playerId;
}

HexagonGrid* Player::hexagonGrid() const{
    return m_hexagonGrid;
}

QString Player::playerName() const{
    return m_playerName;
}

int Player::pineconeNumber() const{
    return m_pineconeNumber;
}

void Player::setPineconeNumber(int newPineconeNumber){
    m_pineconeNumber = newPineconeNumber;
}

bool Player::pineconeButtonActivated() const{
    return m_pineconeButtonActivated;
}

void Player::setPineconeButtonActivated(bool newPineconeButtonActivated){
    m_pineconeButtonActivated = newPineconeButtonActivated;
}

std::map<QString, int> Player::animalPoints() const{
    return m_animalPoints;
}

std::map<QString, int> Player::habitatScores() const{
    return m_habitatScores;
}

bool Player::myTurn() const{
    return m_myTurn;
}

void Player::setMyTurn(bool newMyTurn){
    m_myTurn = newMyTurn;
}

void Player::setHexagonGrid(HexagonGrid *newHexagonGrid)
{
    m_hexagonGrid = newHexagonGrid;
}

void Player::calculateScore()
{
    Scoring score(*this);
    m_animalPoints = score.playerAnimalScore();
    m_habitatScores = score.playerHabitatScores();

    // TODO: Remove
    qDebug() << "\n*****HABITAT SCORE*****";
    for(auto& h : m_habitatScores)
        qDebug() << h.first.toUtf8().constData() << "-" << h.second;
    qDebug() << "\n";
}

