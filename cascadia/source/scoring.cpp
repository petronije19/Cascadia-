#include "scoring.h"

#include <algorithm>
#include <unordered_set>
#include <utility>
#include <vector>

Scoring::Scoring(const Player &player) : m_player(player)
{
    m_playerAnimalScores  = calculatePlayerAnimalScore(player);
    m_playerHabitatScores = calculatePlayerHabitatsScore(player);
}

Scoring::~Scoring() {}

std::map<QString, int> Scoring::calculatePlayerAnimalScore(Player player)
{
    std::map<QString, int> animalScores;
    animalScores["elk"]    = 0;
    animalScores["bear"]   = 0;
    animalScores["hawk"]   = 0;
    animalScores["fox"]    = 0;
    animalScores["salmon"] = 0;

    HexagonGrid *grid      = player.hexagonGrid();
    animalScores["elk"]    = calculateElkScore(grid);
    animalScores["bear"]   = calculateBearScore(grid);
    animalScores["hawk"]   = calculateHawkScore(grid);
    animalScores["fox"]    = calculateFoxScore(grid);
    animalScores["salmon"] = calculateSalmonScore(grid);

    m_playerAnimalScores = animalScores;

    return animalScores;
}

QVector<std::pair<int, int>> Scoring::findNeighborsWithToken(HexagonGrid               *grid,
                                                             const std::pair<int, int> &startTile,
                                                             const QString             &token)
{
    QVector<std::pair<int, int>> neighborsWithToken;
    auto                        neighbours = grid->getNeighbours(startTile.first, startTile.second);
    QVector<QVector<Hexagon *>> playerTiles = grid->getTiles();

    for (const auto &neighbour : neighbours)
    {
        TileData *neighbourTile = playerTiles[neighbour.first][neighbour.second]->getTileData();
        if (neighbourTile->getPlacedToken() == token)
        {
            neighborsWithToken.push_back(neighbour);
        }
    }

    return neighborsWithToken;
}

int Scoring::calculateElkScore(HexagonGrid *grid)
{
    std::vector<std::pair<int, int>>                  allElkTokens;
    std::unordered_set<std::pair<int, int>, PairHash> usedElkTokenIDs;
    std::vector<std::vector<std::pair<int, int>>>     confirmedElkLines;

    static const std::unordered_map<int, int> elkScoringValues = {{1, 2}, {2, 5}, {3, 9}, {4, 13}};

    // Prvo, pronaći sve "elk" tokene
    QVector<QVector<Hexagon *>> playerTiles = grid->getTiles();
    for (auto &vecHex : playerTiles)
    {
        for (auto *hex : vecHex)
        {
            TileData *tile = hex->getTileData();
            if (tile->getPlacedToken() == "elk")
            {
                allElkTokens.push_back({tile->getRow(), tile->getCol()});
            }
        }
    }

    // Ako postoje "elk" tokeni, generiši linije
    if (!allElkTokens.empty())
    {
        if (allElkTokens.size() == 1)
        {
            // Ako postoji samo jedan token, dodajte ga kao liniju
            confirmedElkLines.push_back(allElkTokens);
            usedElkTokenIDs.insert(allElkTokens[0]);
        }
        else
        {
            generateAllElkLines(grid, allElkTokens, confirmedElkLines, usedElkTokenIDs);
        }
    }

    // Računanje poena za svaku liniju jelena
    int totalScore = 0;
    for (const auto &elkLine : confirmedElkLines)
    {
        int elkInLineNum = elkLine.size();
        totalScore += elkScoringValues.at(std::min(elkInLineNum, 4)); // Limitiraj na 4
    }

    return totalScore;
}

void Scoring::generateAllElkLines(
    HexagonGrid *grid, std::vector<std::pair<int, int>> &allElkTokens,
    std::vector<std::vector<std::pair<int, int>>>     &confirmedElkLines,
    std::unordered_set<std::pair<int, int>, PairHash> &usedElkTokenIDs)
{
    for (const auto &startToken : allElkTokens)
    {
        if (usedElkTokenIDs.find(startToken) == usedElkTokenIDs.end())
        {
            std::vector<std::pair<int, int>> elkLine;
            findElkLine(grid, startToken, elkLine, usedElkTokenIDs);
            if (!elkLine.empty())
            {
                confirmedElkLines.push_back(elkLine);
            }
        }
    }
}

void Scoring::processStandaloneElkLine(
    std::vector<std::pair<int, int>>                  &elkLine,
    std::vector<std::vector<std::pair<int, int>>>     &confirmedElkLines,
    std::unordered_set<std::pair<int, int>, PairHash> &usedElkTokenIDs)
{
    if (elkLine.size() <= 4)
    {
        confirmedElkLines.push_back(elkLine);
        usedElkTokenIDs.insert(elkLine.begin(), elkLine.end());
    }
    else
    {
        for (size_t i = 0; i < elkLine.size(); i += 4)
        {
            std::vector<std::pair<int, int>> chunk(
                elkLine.begin() + i, elkLine.begin() + std::min(i + 4, elkLine.size()));
            confirmedElkLines.push_back(chunk);
            usedElkTokenIDs.insert(chunk.begin(), chunk.end());
        }
    }
}

void Scoring::findElkLine(HexagonGrid *grid, const std::pair<int, int> &startToken,
                          std::vector<std::pair<int, int>>                  &elkLine,
                          std::unordered_set<std::pair<int, int>, PairHash> &usedElkTokenIDs)
{
    std::vector<std::pair<int, int>> stack = {startToken};

    while (!stack.empty())
    {
        auto token = stack.back();
        stack.pop_back();

        if (usedElkTokenIDs.find(token) != usedElkTokenIDs.end())
            continue;
        usedElkTokenIDs.insert(token);
        elkLine.push_back(token);

        // Prolazak kroz susede i dodavanje u liniju
        auto                        neighbours  = grid->getNeighbours(token.first, token.second);
        QVector<QVector<Hexagon *>> playerTiles = grid->getTiles();
        for (const auto &neighbour : neighbours)
        {
            if (playerTiles[neighbour.first][neighbour.second]->getTileData()->getPlacedToken() ==
                    "elk" &&
                usedElkTokenIDs.find(neighbour) == usedElkTokenIDs.end())
            {
                stack.push_back(neighbour);
            }
        }
    }
}

int Scoring::calculateBearScore(HexagonGrid *grid)
{
    static const std::unordered_map<int, int> bearScoringValues = {
        {1, 4}, {2, 11}, {3, 19}, {4, 27}};

    std::unordered_set<std::pair<int, int>, PairHash> usedBearTokens;
    int                                               confirmedBearPairs = 0;

    QVector<QVector<Hexagon *>> playerTiles = grid->getTiles();
    for (auto &vecHex : playerTiles)
    {
        for (auto *hex : vecHex)
        {
            TileData *tile = hex->getTileData();
            if (tile->getPlacedToken() == "bear")
            {
                auto tokenPos = std::make_pair(tile->getRow(), tile->getCol());

                if (usedBearTokens.find(tokenPos) != usedBearTokens.end())
                {
                    continue;
                }

                std::vector<std::pair<int, int>> potentialBearPairs;
                auto neighbourTiles = grid->getNeighbours(tile->getRow(), tile->getCol());

                // Provera da li susedna plocica sadrzi medveda
                for (const auto &neighbour : neighbourTiles)
                {
                    auto neighbourTile =
                        playerTiles[neighbour.first][neighbour.second]->getTileData();
                    if (neighbourTile->getPlacedToken() == "bear")
                    {
                        potentialBearPairs.push_back({neighbour.first, neighbour.second});
                    }
                }

                // Ako postoji tacno jedan sused
                if (potentialBearPairs.size() == 1)
                {
                    auto potentialNeighbour = potentialBearPairs[0];
                    auto pairNeighbourTiles =
                        grid->getNeighbours(potentialNeighbour.first, potentialNeighbour.second);
                    std::vector<std::pair<int, int>> additionalBears;
                    for (const auto &neighbour : pairNeighbourTiles)
                    {
                        auto neighbourTile =
                            playerTiles[neighbour.first][neighbour.second]->getTileData();
                        if (neighbourTile->getPlacedToken() == "bear")
                        {
                            additionalBears.push_back({neighbour.first, neighbour.second});
                        }
                    }

                    // Ako susedan medved ima samo jednog suseda(pocetnog medveda)
                    if (additionalBears.size() == 1)
                    {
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
    if (confirmedBearPairs != 0)
    {
        totalBearScore = bearScoringValues.at(std::min(confirmedBearPairs, 4)); // Max 4 pairs
    }

    return totalBearScore;
}

int Scoring::calculateHawkScore(HexagonGrid *grid)
{
    static const std::unordered_map<int, int> hawkScoringValues = {
        {0, 0}, {1, 2}, {2, 5}, {3, 8}, {4, 11}, {5, 14}, {6, 18}, {7, 22}, {8, 26}};

    int                         numIsolatedHawks = 0;
    QVector<QVector<Hexagon *>> playerTiles      = grid->getTiles();

    for (auto &vecHex : playerTiles)
    {
        for (auto *hex : vecHex)
        {
            TileData *tile = hex->getTileData();
            if (tile->getPlacedToken() == "hawk")
            {
                // Proveri susedne pločice
                auto neighbours        = grid->getNeighbours(tile->getRow(), tile->getCol());
                bool neighbouringHawks = false;

                for (const auto &neighbour : neighbours)
                {
                    TileData *neighbourTile =
                        playerTiles[neighbour.first][neighbour.second]->getTileData();
                    if (neighbourTile->getPlacedToken() == "hawk")
                    {
                        neighbouringHawks = true;
                        break;
                    }
                }

                // Ako nema susednih sokola, povećaj brojač
                if (!neighbouringHawks)
                {
                    numIsolatedHawks++;
                }
            }
        }
    }

    // Limit sokola
    numIsolatedHawks = std::min(numIsolatedHawks, 8);

    return hawkScoringValues.at(numIsolatedHawks);
}

int Scoring::calculateFoxScore(HexagonGrid *grid)
{
    static const std::unordered_map<int, int> foxScoringValues = {
        {1, 1}, {2, 2}, {3, 3}, {4, 4}, {5, 5}};

    int                         totalFoxScore = 0;
    QVector<QVector<Hexagon *>> playerTiles   = grid->getTiles();

    for (auto &vecHex : playerTiles)
    {
        for (auto *hex : vecHex)
        {
            TileData *tile = hex->getTileData();
            if (tile->getPlacedToken() == "fox")
            {
                // Pronadji sve jedinstvene susede
                auto neighbourTiles = grid->getNeighbours(tile->getRow(), tile->getCol());
                std::unordered_set<QString> neighbouringAnimals;

                for (const auto &neighbour : neighbourTiles)
                {
                    TileData *neighbourTile =
                        playerTiles[neighbour.first][neighbour.second]->getTileData();
                    QString neighbourToken = neighbourTile->getPlacedToken();
                    if (neighbourToken != "")
                    {
                        neighbouringAnimals.insert(neighbourToken);
                    }
                }

                int numUniqueAnimals = neighbouringAnimals.size();

                if (foxScoringValues.find(numUniqueAnimals) != foxScoringValues.end())
                {
                    totalFoxScore += foxScoringValues.at(numUniqueAnimals);
                }
            }
        }
    }

    return totalFoxScore;
}

int Scoring::calculateSalmonScore(HexagonGrid *grid)
{
    static const std::unordered_map<int, int> salmonScoringValues = {
        {1, 2}, {2, 4}, {3, 7}, {4, 11}, {5, 15}, {6, 20}, {7, 26}};

    std::unordered_set<std::pair<int, int>, PairHash> usedSalmonTiles;
    int                                               totalScore  = 0;
    QVector<QVector<Hexagon *>>                       playerTiles = grid->getTiles();
    for (auto &vecHex : playerTiles)
    {
        for (auto *hex : vecHex)
        {
            TileData *tile = hex->getTileData();
            if (tile->getPlacedToken() == "salmon" &&
                usedSalmonTiles.find({tile->getRow(), tile->getCol()}) == usedSalmonTiles.end())
            {
                // Pronalazi sve povezane pločice lososa
                std::vector<std::pair<int, int>> salmonRun =
                    findSalmonRun(grid, {tile->getRow(), tile->getCol()});

                // Dodavanje pločica u obrađene
                for (const auto &tile : salmonRun)
                {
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

std::vector<std::pair<int, int>> Scoring::findSalmonRun(HexagonGrid               *grid,
                                                        const std::pair<int, int> &startTile)
{
    std::vector<std::pair<int, int>>                  runTiles;
    std::unordered_set<std::pair<int, int>, PairHash> visited;
    std::vector<std::pair<int, int>>                  stack = {startTile};

    while (!stack.empty())
    {
        auto tile = stack.back();
        stack.pop_back();

        if (visited.find(tile) != visited.end())
            continue;
        visited.insert(tile);
        runTiles.push_back(tile);

        // Prolazak kroz susedne pločice
        auto                        neighbours  = grid->getNeighbours(tile.first, tile.second);
        QVector<QVector<Hexagon *>> playerTiles = grid->getTiles();
        for (const auto &neighbour : neighbours)
        {
            if (playerTiles[neighbour.first][neighbour.second]->getTileData()->getPlacedToken() ==
                    "salmon" &&
                visited.find(neighbour) == visited.end())
            {
                stack.push_back(neighbour);
            }
        }
    }

    return runTiles;
}

std::map<QString, int> Scoring::playerAnimalScore() const
{
    return m_playerAnimalScores;
}

std::map<QString, int> Scoring::playerHabitatScores() const
{
    return m_playerHabitatScores;
}

std::map<QString, int> Scoring::calculatePlayerHabitatsScore(Player player)
{
    std::map<QString, int> habitatScores;
    habitatScores["mountain"] = 0;
    habitatScores["swamp"]    = 0;
    habitatScores["desert"]   = 0;
    habitatScores["forest"]   = 0;
    habitatScores["lake"]     = 0;

    HexagonGrid                *grid  = player.hexagonGrid();
    QVector<QVector<Hexagon *>> tiles = grid->getTiles();
    int                         rows  = grid->getRows();
    int                         cols  = grid->getCols();
    for (int row = 0; row < rows; row++)
        for (int col = 0; col < cols; col++)
            if (tiles[row][col]->getTileData()->getPlacedTile())
            {
                QVector<QString>       habitats = tiles[row][col]->getTileData()->getHabitats();
                QVector<QVector<bool>> visited(rows, QVector<bool>(cols, false));
                int newScore = calculateHabitat(tiles, row, col, habitats[0], 0, visited);
                habitatScores[habitats[0]] = std::max(habitatScores[habitats[0]], newScore);

                if (habitats.size() == 2)
                {
                    for (int row = 0; row < visited.size(); ++row)
                        visited[row].fill(false);
                    newScore = calculateHabitat(tiles, row, col, habitats[1], 0, visited);
                    habitatScores[habitats[1]] = std::max(habitatScores[habitats[1]], newScore);
                }
            }
    m_playerHabitatScores = habitatScores;

    return habitatScores;
}

int Scoring::calculateHabitat(QVector<QVector<Hexagon *>> &tiles, int row, int col, QString habitat,
                              int score, QVector<QVector<bool>> &visited)
{
    visited[row][col] = true;
    score += 1;

    std::map<QString, QString>             currentSides = habitatSides(tiles, row, col);
    QVector<std::tuple<int, int, QString>> neighbours   = getNeighbours(tiles, row, col);

    for (auto &[nRow, nCol, currentSide] : neighbours)
        if (currentSides[currentSide] == habitat &&
            tiles[nRow][nCol]->getTileData()->getPlacedTile() && !visited[nRow][nCol])
        {
            std::map<QString, QString> nbhSides = habitatSides(tiles, nRow, nCol);
            QString                    nbhSide  = getAdjacentSide(currentSide);
            if (currentSides[currentSide] == nbhSides[nbhSide])
                score += calculateHabitat(tiles, nRow, nCol, habitat, 0, visited);
        }

    return score;
}

QVector<std::tuple<int, int, QString>> Scoring::getNeighbours(QVector<QVector<Hexagon *>> &tiles,
                                                              int row, int col)
{
    QVector<std::tuple<int, int, QString>> neighbours;

    int colOffsetEvenRow[] = {-1, 0, 1, 0, -1, -1};
    int rowOffsetEvenRow[] = {-1, -1, 0, 1, 1, 0};

    int colOffsetOddRow[] = {0, 1, 1, 1, 0, -1};
    int rowOffsetOddRow[] = {-1, -1, 0, 1, 1, 0};

    const int *colOffset = (row % 2 == 0) ? colOffsetEvenRow : colOffsetOddRow;
    const int *rowOffset = (row % 2 == 0) ? rowOffsetEvenRow : rowOffsetOddRow;

    QVector<QString> directions = {"Top-Left",     "Top-Right",   "Right",
                                   "Bottom-Right", "Bottom-Left", "Left"};

    for (int i = 0; i < 6; ++i)
    {
        int newRow = row + rowOffset[i];
        int newCol = col + colOffset[i];
        if (newRow >= 0 && newRow < tiles.size() && newCol >= 0 && newCol < tiles[newRow].size())
            neighbours.append({newRow, newCol, directions[i]});
    }

    return neighbours;
}

std::map<QString, QString> Scoring::habitatSides(QVector<QVector<Hexagon *>> &tiles, int row,
                                                 int col)
{
    std::map<QString, QString> sides;
    QVector<QString>           sideNames = {"Top-Left",     "Top-Right",   "Right",
                                            "Bottom-Right", "Bottom-Left", "Left"};
    QVector<QString>           habitats  = tiles[row][col]->getTileData()->getHabitats();

    if (habitats.size() == 1)
        for (const auto &sn : sideNames)
            sides[sn] = habitats[0];
    else
    {
        std::vector<QString> habs     = {habitats[0], habitats[1], habitats[1],
                                         habitats[1], habitats[0], habitats[0]};
        int                  rotation = tiles[row][col]->getTileData()->getRotation();
        std::rotate(habs.rbegin(), habs.rbegin() + (rotation / 60), habs.rend());
        for (int i = 0; i < 6; i++)
            sides[sideNames[i]] = habs[i];
    }

    return sides;
}

QString Scoring::getAdjacentSide(QString side)
{
    if (side == "Top-Right")
        return "Bottom-Left";
    else if (side == "Top-Left")
        return "Bottom-Right";
    else if (side == "Right")
        return "Left";
    else if (side == "Left")
        return "Right";
    else if (side == "Bottom-Right")
        return "Top-Left";
    else if (side == "Bottom-Left")
        return "Top-Right";
    else
        return "Unknown";
}
