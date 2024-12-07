#ifndef SCORING_H
#define SCORING_H
#include "player.h"
#include "hexagongrid.h"

class Scoring {
public:
    Scoring(Player player);

    int calculatePlayerAnimalScore(Player player);
    int calculatePlayerHabitatsScore(Player player);

    int calculateElkScore(HexagonGrid* grid);
    int calculateBearScore(HexagonGrid* grid);
    int calculateHawkScore(HexagonGrid* grid);
    int calculateFoxScore(HexagonGrid* grid);
    int calculateSalmonScore(HexagonGrid* grid);

    int checkNumberOfNeighboursWithSameToken(int row, int col, QString token);

    // int calculateMountainScore(HexagonGrid grid);
    // int calculateMarshScore(HexagonGrid grid);
    // int calculatePrerieScore(HexagonGrid grid);
    // int calculateRiverScore(HexagonGrid grid);
    // int calculateForestScore(HexagonGrid grid);

private:
    Player m_player;
    int m_playerAnimalScore;
    int m_playerHabitatScore;
};

#endif // SCORING_H
