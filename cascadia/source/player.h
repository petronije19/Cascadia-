#ifndef PLAYER_H
#define PLAYER_H

#include "hexagongrid.h"
#include <map>
#include <QString>
#include "serializable.h"

class Player : public Serializable{
public:
    Player();
    Player(const Player& other);
    Player(QString playerName);
    Player(int id,
           const QString &username,
           QVector<TileData> &centralTilesList);
    QVariant toVariant() const override;
    void fromVariant(const QVariant &variant) override;
    void print();

    int playerId() const;
    HexagonGrid* hexagonGrid() const;
    QString playerName() const;
    int pineconeNumber() const;
    void setPineconeNumber(int newPineconeNumber);
    bool pineconeButtonActivated() const;
    void setPineconeButtonActivated(bool newPineconeButtonActivated);
    std::map<QString, int> animalPoints() const;
    std::map<QString, int> habitatScores() const;
    bool myTurn() const;
    void setMyTurn(bool newMyTurn);

    QVector<TileData> getCentralTiles();
    void setCentralTiles(QVector<TileData> &centralTilesList);

    void setHexagonGrid(HexagonGrid *newHexagonGrid);
    void calculateScore();

    void setPlayerId(int newPlayerId);
    int getPlayerId();

private:
    int m_playerId;
    HexagonGrid* m_hexagonGrid;
    QString m_playerName;
    int m_pineconeNumber;
    bool m_pineconeButtonActivated;
    std::map<QString, int> m_animalPoints;
    std::map<QString, int> m_habitatScores;
    bool m_myTurn;
};

#endif // PLAYER_H
