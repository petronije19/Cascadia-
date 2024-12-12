#include "scoring.h"
#include<unordered_set>
#include <vector>
#include <utility>
#include<algorithm>


struct PairHash {
    template <typename T1, typename T2>
    std::size_t operator()(const std::pair<T1, T2>& pair) const {
        return std::hash<T1>()(pair.first) ^ std::hash<T2>()(pair.second);
    }
};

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

QVector<std::pair<int, int>> Scoring::findNeighborsWithToken(HexagonGrid* grid,
                                                                 const std::pair<int, int>& startTile,
                                                                 const QString& token) {
    QVector<std::pair<int, int>> neighborsWithToken;
    auto neighbours = grid->getNeighbours(startTile.first, startTile.second);
    QVector<QVector<Hexagon *>> playerTiles = grid->getBoardTiles();

    for (const auto& neighbour : neighbours) {
        TileData* neighbourTile = playerTiles[neighbour.first][neighbour.second]->getTileData();
        if (neighbourTile->getPlacedToken() == token) {
            neighborsWithToken.push_back(neighbour);
        }
    }

    return neighborsWithToken;
}

int Scoring::calculateElkScore(HexagonGrid* grid) {
    std::vector<std::pair<int, int>> allElkTokens;
    std::unordered_set<std::pair<int, int>, PairHash> usedElkTokenIDs;
    std::vector<std::vector<std::pair<int, int>>> confirmedElkLines;

    static const std::unordered_map<int, int> elkScoringValues = {
        {1, 2}, {2, 5}, {3, 9}, {4, 13}
    };

    // Prvo, pronaći sve "elk" tokene
    QVector<QVector<Hexagon *>> playerTiles =grid->getBoardTiles();
    for (auto& vecHex : playerTiles) {
        for (auto* hex:vecHex) {
            TileData* tile=hex->getTileData();
            if (tile->getPlacedToken() == "elk") {
                allElkTokens.push_back({tile->getRow(), tile->getCol()});
            }
        }
    }

    // Ako postoje "elk" tokeni, generiši linije
    if (!allElkTokens.empty()) {
        if (allElkTokens.size() == 1) {
            // Ako postoji samo jedan token, dodajte ga kao liniju
            confirmedElkLines.push_back(allElkTokens);
            usedElkTokenIDs.insert(allElkTokens[0]);
        } else {
            generateAllElkLines(grid, allElkTokens, confirmedElkLines, usedElkTokenIDs);
        }
    }

    // Računanje poena za svaku liniju jelena
    int totalScore = 0;
    for (const auto& elkLine : confirmedElkLines) {
        int elkInLineNum = elkLine.size();
        totalScore += elkScoringValues.at(std::min(elkInLineNum, 4));  // Limitiraj na 4
    }

    return totalScore;
}

void Scoring::generateAllElkLines(HexagonGrid* grid,
                                  std::vector<std::pair<int, int>>& allElkTokens,
                                  std::vector<std::vector<std::pair<int, int>>>& confirmedElkLines,
                                  std::unordered_set<std::pair<int, int>, PairHash>& usedElkTokenIDs) {
    for (const auto& startToken : allElkTokens) {
        if (usedElkTokenIDs.find(startToken) == usedElkTokenIDs.end()) {
            std::vector<std::pair<int, int>> elkLine;
            findElkLine(grid, startToken, elkLine, usedElkTokenIDs);
            if (!elkLine.empty()) {
                confirmedElkLines.push_back(elkLine);
            }
        }
    }
}

void Scoring::processStandaloneElkLine(std::vector<std::pair<int, int>>& elkLine,
                                       std::vector<std::vector<std::pair<int, int>>>& confirmedElkLines,
                                       std::unordered_set<std::pair<int, int>, PairHash>& usedElkTokenIDs) {
    if (elkLine.size() <= 4) {
        confirmedElkLines.push_back(elkLine);
        usedElkTokenIDs.insert(elkLine.begin(), elkLine.end());
    } else {
        for (size_t i = 0; i < elkLine.size(); i += 4) {
            std::vector<std::pair<int, int>> chunk(elkLine.begin() + i, elkLine.begin() + std::min(i + 4, elkLine.size()));
            confirmedElkLines.push_back(chunk);
            usedElkTokenIDs.insert(chunk.begin(), chunk.end());
        }
    }
}

void Scoring::findElkLine(HexagonGrid* grid,
                          const std::pair<int, int>& startToken,
                          std::vector<std::pair<int, int>>& elkLine,
                          std::unordered_set<std::pair<int, int>, PairHash>& usedElkTokenIDs) {
    std::vector<std::pair<int, int>> stack = {startToken};

    while (!stack.empty()) {
        auto token = stack.back();
        stack.pop_back();

        if (usedElkTokenIDs.find(token) != usedElkTokenIDs.end()) continue;
        usedElkTokenIDs.insert(token);
        elkLine.push_back(token);

        // Prolazak kroz susede i dodavanje u liniju
        auto neighbours = grid->getNeighbours(token.first, token.second);
        QVector<QVector<Hexagon *>> playerTiles = grid->getBoardTiles();
        for (const auto& neighbour : neighbours) {
            if (playerTiles[neighbour.first][neighbour.second]->getTileData()->getPlacedToken() == "elk" &&
                usedElkTokenIDs.find(neighbour) == usedElkTokenIDs.end()) {
                stack.push_back(neighbour);
            }
        }
    }
}


int Scoring::calculateBearScore(HexagonGrid* grid) {
    static const std::unordered_map<int, int> bearScoringValues = {
        {1, 4}, {2, 11}, {3, 19}, {4, 27}
    };

    std::unordered_set<std::pair<int, int>, PairHash> usedBearTokens;
    int confirmedBearPairs = 0;

    QVector<QVector<Hexagon*>> playerTiles = grid->getBoardTiles();
    for(auto& vecHex : playerTiles) {
        for(auto* hex : vecHex) {
            TileData* tile = hex->getTileData();
            if(tile->getPlacedToken() == "bear") {
                auto tokenPos = std::make_pair(tile->getRow(), tile->getCol());

                if(usedBearTokens.find(tokenPos) != usedBearTokens.end()) {
                    continue;
                }

                std::vector<std::pair<int, int>> potentialBearPairs;
                auto neighbourTiles = grid->getNeighbours(tile->getRow(), tile->getCol());

                // Provera da li susedna plocica sadrzi medveda
                for(const auto& neighbour : neighbourTiles) {
                    auto neighbourTile = playerTiles[neighbour.first][neighbour.second]->getTileData();
                    if(neighbourTile->getPlacedToken() == "bear") {
                        potentialBearPairs.push_back({neighbour.first, neighbour.second});
                    }
                }

                // Ako postoji tacno jedan sused
                if(potentialBearPairs.size() == 1) {
                    auto potentialNeighbour = potentialBearPairs[0];
                    auto pairNeighbourTiles = grid->getNeighbours(potentialNeighbour.first, potentialNeighbour.second);
                    std::vector<std::pair<int, int>> additionalBears;
                    for(const auto& neighbour : pairNeighbourTiles) {
                        auto neighbourTile = playerTiles[neighbour.first][neighbour.second]->getTileData();
                        if(neighbourTile->getPlacedToken() == "bear") {
                            additionalBears.push_back({neighbour.first, neighbour.second});
                        }
                    }

                    // Ako susedan medved ima samo jednog suseda(pocetnog medveda)
                    if(additionalBears.size() == 1) {
                        confirmedBearPairs++;
                    }
                }

                // Oznaci da je tekuci par iskoriscen
                usedBearTokens.insert(tokenPos);
                usedBearTokens.insert(potentialBearPairs.begin(), potentialBearPairs.end());
            }
        }
    }

    int totalBearScore = 0;
    if(confirmedBearPairs != 0) {
        totalBearScore = bearScoringValues.at(std::min(confirmedBearPairs, 4));  // Max 4 pairs
    }

    return totalBearScore;
}


int Scoring::calculateHawkScore(HexagonGrid* grid) {
    static const std::unordered_map<int, int> hawkScoringValues = {
        {0, 0}, {1, 2}, {2, 5}, {3, 8}, {4, 11}, {5, 14}, {6, 18}, {7, 22}, {8, 26}
    };

    int numIsolatedHawks = 0;
    QVector<QVector<Hexagon*>> playerTiles = grid->getBoardTiles();

    for (auto& vecHex : playerTiles) {
        for (auto* hex : vecHex) {
            TileData* tile = hex->getTileData();
            if (tile->getPlacedToken() == "hawk") {
                // Proveri susedne pločice
                auto neighbours = grid->getNeighbours(tile->getRow(), tile->getCol());
                bool neighbouringHawks = false;

                for (const auto& neighbour : neighbours) {
                    TileData* neighbourTile = playerTiles[neighbour.first][neighbour.second]->getTileData();
                    if (neighbourTile->getPlacedToken() == "hawk") {
                        neighbouringHawks = true;
                        break;
                    }
                }

                // Ako nema susednih sokola, povećaj brojač
                if (!neighbouringHawks) {
                    numIsolatedHawks++;
                }
            }
        }
    }

    // Limit sokola
    numIsolatedHawks = std::min(numIsolatedHawks, 8);


    return hawkScoringValues.at(numIsolatedHawks);
}


int Scoring::calculateFoxScore(HexagonGrid* grid) {
    static const std::unordered_map<int, int> foxScoringValues = {
        {1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}
    };

    int totalFoxScore = 0;
    QVector<QVector<Hexagon*>> playerTiles = grid->getBoardTiles();

    for (auto& vecHex : playerTiles) {
        for (auto* hex : vecHex) {
            TileData* tile = hex->getTileData();
            if (tile->getPlacedToken() == "fox") {
                //auto tokenPos = std::make_pair(tile->getRow(), tile->getCol());

                // Pronadji sve jedinstvene susede
                auto neighbourTiles = grid->getNeighbours(tile->getRow(), tile->getCol());
                std::unordered_set<QString> neighbouringAnimals;

                for (const auto& neighbour : neighbourTiles) {
                    TileData* neighbourTile = playerTiles[neighbour.first][neighbour.second]->getTileData();
                    QString neighbourToken = neighbourTile->getPlacedToken();
                    if (neighbourToken != "") {
                        neighbouringAnimals.insert(neighbourToken);
                    }
                }

                int numUniqueAnimals = neighbouringAnimals.size();

                if (foxScoringValues.find(numUniqueAnimals) != foxScoringValues.end()) {
                    totalFoxScore += foxScoringValues.at(numUniqueAnimals);
                }
            }
        }
    }

    return totalFoxScore;
}

int Scoring::calculateSalmonScore(HexagonGrid* grid) {
    static const std::unordered_map<int, int> salmonScoringValues = {
        {1, 2}, {2, 4}, {3, 7}, {4, 11}, {5, 15}, {6, 20}, {7, 26}
    };


    std::unordered_set<std::pair<int, int>,PairHash> usedSalmonTiles;
    int totalScore = 0;
    QVector<QVector<Hexagon *>> playerTiles = grid->getBoardTiles();
    for (auto& vecHex : playerTiles) {
        for (auto* hex:vecHex) {
            TileData* tile=hex->getTileData();
            if (tile->getPlacedToken() == "salmon" &&
                usedSalmonTiles.find({tile->getRow(), tile->getCol()}) == usedSalmonTiles.end()) {
                // Pronalazi sve povezane pločice lososa
                std::vector<std::pair<int, int>> salmonRun = findSalmonRun(grid, {tile->getRow(), tile->getCol()});

                // Dodavanje pločica u obrađene
                for (const auto& tile : salmonRun) {
                    usedSalmonTiles.insert(tile);
                }

                // Izračunavanje poena za trenutni niz lososa
                int runSize = salmonRun.size();
                totalScore += salmonScoringValues.at(std::min(runSize, 7));
            }
        }
    }

    return totalScore;
}

std::vector<std::pair<int, int>> Scoring::findSalmonRun(HexagonGrid* grid, const std::pair<int, int>& startTile) {
    std::vector<std::pair<int, int>> runTiles;
    std::unordered_set<std::pair<int, int>, PairHash> visited;
    std::vector<std::pair<int, int>> stack = {startTile};

    while (!stack.empty()) {
        auto tile = stack.back();
        stack.pop_back();

        if (visited.find(tile) != visited.end()) continue;
        visited.insert(tile);
        runTiles.push_back(tile);

        // Prolazak kroz susedne pločice
        auto neighbours = grid->getNeighbours(tile.first, tile.second);
        QVector<QVector<Hexagon *>> playerTiles = grid->getBoardTiles();
        for (const auto& neighbour : neighbours) {
            if (playerTiles[neighbour.first][neighbour.second]->getTileData()->getPlacedToken() == "salmon" &&
                visited.find(neighbour) == visited.end()) {
                stack.push_back(neighbour);
            }
        }
    }

    return runTiles;
}

int Scoring::playerAnimalScore() const
{
    return m_playerAnimalScore;
}

int Scoring::playerHabitatScore() const
{
    return m_playerHabitatScore;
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
