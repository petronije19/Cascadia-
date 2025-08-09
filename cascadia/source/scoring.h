#ifndef SCORING_H
#define SCORING_H

#include <unordered_set>

#include "hexagongrid.h"
#include "player.h"

class Scoring
{
  public:
    struct PairHash
    {
        template <typename T1, typename T2>
        std::size_t operator()(const std::pair<T1, T2> &pair) const
        {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };

    Scoring(const Player &player);
    ~Scoring();

    std::map<QString, int> calculatePlayerAnimalScore(Player player);
    std::map<QString, int> calculatePlayerHabitatsScore(Player player);
    int calculateHabitat(QVector<QVector<Hexagon *>> &tiles, int row, int col, QString habitat,
                         int score, QVector<QVector<bool>> &visited);
    QVector<std::tuple<int, int, QString>> getNeighbours(QVector<QVector<Hexagon *>> &tiles,
                                                         int row, int col);
    QString                                getAdjacentSide(QString side);
    std::map<QString, QString> habitatSides(QVector<QVector<Hexagon *>> &tiles, int row, int col);

    QVector<std::pair<int, int>> findNeighborsWithToken(HexagonGrid               *grid,
                                                        const std::pair<int, int> &startTile,
                                                        const QString             &token);

    int calculateElkScore(HexagonGrid *grid);
    int calculateBearScore(HexagonGrid *grid);
    int calculateHawkScore(HexagonGrid *grid);
    int calculateFoxScore(HexagonGrid *grid);
    int calculateSalmonScore(HexagonGrid *grid);

    std::vector<std::pair<int, int>> findSalmonRun(HexagonGrid               *grid,
                                                   const std::pair<int, int> &startTile);

    void generateAllElkLines(HexagonGrid *grid, std::vector<std::pair<int, int>> &allElkTokens,
                             std::vector<std::vector<std::pair<int, int>>>     &confirmedElkLines,
                             std::unordered_set<std::pair<int, int>, PairHash> &usedElkTokenIDs);

    void
    processStandaloneElkLine(std::vector<std::pair<int, int>>                  &elkLine,
                             std::vector<std::vector<std::pair<int, int>>>     &confirmedElkLines,
                             std::unordered_set<std::pair<int, int>, PairHash> &usedElkTokenIDs);

    void findElkLine(HexagonGrid *grid, const std::pair<int, int> &startToken,
                     std::vector<std::pair<int, int>>                  &elkLine,
                     std::unordered_set<std::pair<int, int>, PairHash> &usedElkTokenIDs);

    std::map<QString, int> playerAnimalScore() const;
    std::map<QString, int> playerHabitatScores() const;

  private:
    Player                 m_player;
    std::map<QString, int> m_playerAnimalScores;
    std::map<QString, int> m_playerHabitatScores;
};

#endif // SCORING_H
