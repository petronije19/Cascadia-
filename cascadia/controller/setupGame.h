#ifndef SETUPGAME_H
#define SETUPGAME_H

#include <map>

#include "tile.h"

class SetupGame
{
  public:
    SetupGame(int numOfPlayers, QVector<QString> &playerNames);
    ~SetupGame();

    int                    numOfPlayers();
    QVector<QString>       playerNames();
    std::map<QString, int> tokenNumbers();
    QVector<Tile>          allTiles() const;
    QVector<QString>       allTokens() const;
    QVector<Tile>          currentTiles() const;
    QVector<QString>       currentTokens() const;

    QVector<Tile>    setupTiles(int numOfPlayers);
    QVector<QString> setupTokens();

    void        shuffleTiles(QVector<Tile> &data);
    static void shuffleTokens(QVector<QString> &allTokens);

    QVector<Tile>    setupCurrentTiles(QVector<Tile> &allTiles);
    QVector<QString> setupCurrentTokens(QVector<QString> &allTokens);

    bool checkIfAllTokensAreSame(QVector<QString> &tokens) const;

  private:
    int              m_numOfPlayers;
    QVector<QString> m_playerNames;
    QVector<Tile>    m_allTiles;
    QVector<QString> m_allTokens;
    QVector<Tile>    m_currentTiles;
    QVector<QString> m_currentTokens;
};

#endif // SETUPGAME_H
