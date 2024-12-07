#include "scoring.h"

Scoring::Scoring(Player player)
    : m_player(player){
    m_playerAnimalScore = calculatePlayerAnimalScore(player);
    m_playerHabitatScore = calculatePlayerHabitatsScore(player);
}

int Scoring::calculatePlayerAnimalScore(Player player){
    HexagonGrid* grid = player.hexagonGrid();
    int sum = 0;
    sum += calculateElkScore(grid);
    sum += calculateBearScore(grid);
    sum += calculateHawkScore(grid);
    sum += calculateFoxScore(grid);
    sum += calculateSalmonScore(grid);

    return sum;
}

int Scoring::calculateElkScore(HexagonGrid* grid){
    return 0;
}

int Scoring::calculateBearScore(HexagonGrid* grid){
    return 0;
}

int Scoring::calculateHawkScore(HexagonGrid* grid){
    return 0;
}

int Scoring::calculateFoxScore(HexagonGrid* grid){
    return 0;
}

int Scoring::calculateSalmonScore(HexagonGrid* grid){
    return 0;
}

int Scoring::checkNumberOfNeighboursWithSameToken(int row, int col, QString token){
    return 0;
}


int Scoring::calculatePlayerHabitatsScore(Player player){
    HexagonGrid* grid = player.hexagonGrid();
    // int sum = 0;
    // sum += calculateMountainScore(grid);
    // sum += calculateMarshScore(grid);
    // sum += calculatePrerieScore(grid);
    // sum += calculateRiverScore(grid);
    // sum += calculateForestScore(grid);

    // return sum;

    return 0;
}
