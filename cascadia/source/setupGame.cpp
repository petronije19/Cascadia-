#include "setupGame.h"

#include <QDebug>
#include <QVector>
#include <ctime>
#include <stdexcept>

#include "tileStorage.h"

SetupGame::SetupGame(int numOfPlayers, QVector<QString>& playerNames)
    : m_numOfPlayers(numOfPlayers), m_playerNames(playerNames) {
    m_allTiles = setupTiles(m_numOfPlayers);
    m_allTokens = setupTokens();
    m_currentTiles = setupCurrentTiles(m_allTiles);
    m_currentTokens = setupCurrentTokens(m_allTokens);
}

int SetupGame::numOfPlayers() { return m_numOfPlayers; }

QVector<QString> SetupGame::playerNames() { return m_playerNames; }

std::map<QString, int> SetupGame::tokenNumbers() {
    std::map<QString, int> mapToken;

    // change numbers to customize game
    mapToken["bear"] = 20;
    mapToken["fox"] = 20;
    mapToken["salmon"] = 20;
    mapToken["hawk"] = 20;
    mapToken["elk"] = 20;

    return mapToken;
}

QVector<Tile> SetupGame::allTiles() const { return m_allTiles; }

QVector<QString> SetupGame::allTokens() const { return m_allTokens; }

QVector<Tile> SetupGame::currentTiles() const { return m_currentTiles; }

QVector<QString> SetupGame::currentTokens() const { return m_currentTokens; }

QVector<Tile> SetupGame::setupTiles(int numOfPlayers) {
    TileStorage tileStorage("://resources/storage.json", "allTiles");

    QVector<Tile> tiles = tileStorage.allTiles();

    if (tiles.empty()) {
        throw std::runtime_error("Error: No tiles loaded from storage!");
    }
    shuffleTiles(tiles);

    int tilesToDraw = 0;
    switch (numOfPlayers) {
        case 1:
        case 2:
            tilesToDraw = 43;
            break;
        case 3:
            tilesToDraw = 63;
            break;
        case 4:
            tilesToDraw = 83;
            break;
        default:
            throw std::invalid_argument("Invalid number of players!");
    }

    if (tilesToDraw > static_cast<int>(tiles.size())) {
        throw std::runtime_error("Error: Not enough tiles available!");
    }

    QVector<Tile> selectedTiles(tiles.begin(), tiles.begin() + tilesToDraw);
    return selectedTiles;
}

QVector<QString> SetupGame::setupTokens() {
    QVector<QString> allTokens;
    std::map<QString, int> tokens = tokenNumbers();
    auto it = tokens.begin();
    while (it != tokens.end()) {
        while (it->second != 0) {
            allTokens.push_back(it->first);
            it->second--;
        }
        it++;
    }

    shuffleTokens(allTokens);

    return allTokens;
}

void SetupGame::shuffleTiles(QVector<Tile>& data) {
    int n = data.size();
    std::srand(std::time(nullptr));
    while (n > 1) {
        int randomIndex = std::rand() % n;
        --n;
        std::swap(data[n], data[randomIndex]);
    }
}

void SetupGame::shuffleTokens(QVector<QString>& allTokens) {
    int n = allTokens.size();
    std::srand(std::time(nullptr));

    while (n > 1) {
        int randomIndex = std::rand() % n;
        --n;
        std::swap(allTokens[n], allTokens[randomIndex]);
    }
}

QVector<Tile> SetupGame::setupCurrentTiles(QVector<Tile>& allTiles) {
    QVector<Tile> tmpTiles(allTiles.begin(), allTiles.begin() + 4);
    allTiles.erase(allTiles.begin(), allTiles.begin() + 4);

    return tmpTiles;
}

QVector<QString> SetupGame::setupCurrentTokens(QVector<QString>& allTokens) {
    // QVector<QString>tmpTokens(allTokens.begin(), allTokens.begin()+4);
    // while(checkIfAllTokensAreSame(tmpTokens)){
    //     shuffleTokens(allTokens);
    //     tmpTokens.assign(allTokens.begin(), allTokens.begin()+4);
    // }

    // allTokens.erase(allTokens.begin(), allTokens.begin()+4);

    // return tmpTokens;

    // hardcode for Change Duplicate button debug
    QVector<QString> tmpTokens;
    tmpTokens << "bear" << "bear" << "bear" << "elk";
    // Remove these tokens from allTokens to avoid duplicates
    for (const QString& t : tmpTokens) {
        auto it = std::find(allTokens.begin(), allTokens.end(), t);
        if (it != allTokens.end()) {
            allTokens.erase(it);
        }
    }
    return tmpTokens;
}

bool SetupGame::checkIfAllTokensAreSame(QVector<QString>& tokens) const {
    if (tokens.empty()) {
        return false;
    }

    const QString& firstToken = tokens[0];

    for (const auto& token : tokens) {
        if (token != firstToken) {
            return false;
        }
    }

    return true;
}
