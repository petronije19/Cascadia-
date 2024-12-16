#ifndef SCORING_H
#define SCORING_H
#include "player.h"
#include "hexagongrid.h"
#include<unordered_set>

    class Scoring {
public:

    struct PairHash {
        template <typename T1, typename T2>
        std::size_t operator()(const std::pair<T1, T2>& pair) const {
            return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
        }
    };

    Scoring(Player player);

    int calculatePlayerAnimalScore(Player player);
    int calculatePlayerHabitatsScore(Player player);
    int calculateHabitat(QVector<QVector<Hexagon*>>& tiles, int row, int col, QString habitat, int score, QVector<QVector<bool>>& visited);
    QVector<std::pair<int, int>> getNeighbours(QVector<QVector<Hexagon *>>& tiles, int row, int col);
    QString getAdjacentSide(int row, int col, int neighbourRow, int neighbourCol);
    std::map<QString, QString> habitatSides(QVector<QVector<Hexagon *>>& tiles, int row, int col);
    QString getSide(int row, int col, int neighborRow, int neighborCol);

    QVector<std::pair<int, int>> findNeighborsWithToken(HexagonGrid* grid, const std::pair<int, int>& startTile, const QString& token);

    int calculateElkScore(HexagonGrid* grid);
    int calculateBearScore(HexagonGrid* grid);
    int calculateHawkScore(HexagonGrid* grid);
    int calculateFoxScore(HexagonGrid* grid);
    int calculateSalmonScore(HexagonGrid* grid);

    std::vector<std::pair<int, int>>findSalmonRun(HexagonGrid* grid, const std::pair<int, int>& startTile);

    void generateAllElkLines(HexagonGrid* grid, std::vector<std::pair<int, int>>& allElkTokens,
                             std::vector<std::vector<std::pair<int, int>>>& confirmedElkLines,
                             std::unordered_set<std::pair<int, int>, PairHash>& usedElkTokenIDs);

    void processStandaloneElkLine(std::vector<std::pair<int, int>>& elkLine, std::vector<std::vector<std::pair<int, int>>>& confirmedElkLines,
                                  std::unordered_set<std::pair<int, int>, PairHash>& usedElkTokenIDs);

    void findElkLine(HexagonGrid* grid,
                     const std::pair<int, int>& startToken,
                     std::vector<std::pair<int, int>>& elkLine,
                     std::unordered_set<std::pair<int, int>, PairHash>& usedElkTokenIDs);

    int playerAnimalScore() const;
    int playerHabitatScore() const;

private:
    Player m_player;
    int m_playerAnimalScore;
    int m_playerHabitatScore;
};

#endif // SCORING_H
