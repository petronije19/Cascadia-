#include "game.h"

#include <QDebug>
#include <QDesktopServices>

#include "board.h"
#include "resultsWindow.h"
#include "scoring.h"
#include "setupGame.h"
#include "turn.h"

Game::Game(QVector<Tile> currentTiles, QVector<Tile> allTiles, QVector<QString> currentTokens,
           QVector<QString> allTokens, Board *board, QVector<Player *> allPlayers)
    : m_currentTiles(std::move(currentTiles)), m_allTiles(std::move(allTiles)),
      m_currentTokens(std::move(currentTokens)), m_allTokens(std::move(allTokens)), m_board(board)
{
    m_playerOrder          = allPlayers;
    numPlayers             = m_playerOrder.size();
    m_currentHexagons      = m_board->getCurrentHexagons();
    m_currentBoardTokens   = m_board->getCurrentTokens();
    m_currentSelectedTile  = nullptr;
    m_lastPlacedTile       = nullptr;
    m_lastPlacedHexagon    = nullptr;
    m_currentSelectedToken = "";
    m_placedTokenTile      = nullptr;
    m_turnsLeft            = 3;
    m_currentPlayer        = m_playerOrder[0]; // azurira se odmah po pravljenju svakog igraca
    m_turn                 = new Turn();

    if (m_playerOrder.size() == 1)
        m_singleplayer = true;
    else
        m_singleplayer = false;

    processTurnStart();
}

Game::~Game()
{
    delete m_turn;
    m_turn = nullptr;
}

void Game::processTurnStart()
{
    m_confirmButtonClicked                    = false;
    m_currentPlayerUsedPineconeChooseAny      = false;
    m_currentPlayerUsedPineconeClearAllTokens = false;
    m_threeTokensSameChanged                  = false;
    if (m_currentPlayer->pineconeNumber())
    {
        m_board->enablePineconeButton();
    }

    for (int i = 0; i < 4 && !m_allTokens.empty(); i++)
    {
        // qDebug() << "   token[" << i << "] = " << m_currentTokens[i];
    }

    checkDuplicateTokens();
}

void Game::checkDuplicateTokens()
{
    /* 1
     * loop through currentTokens
     * use map to count each token appearances
     * find max and max key
     * if max == 4
     *      -> clearAllTokens()
     * else if max == 3 and threeTokensSameChanged == false
     *      -> threeTokensSame = max key
     *      -> enable Replace Duplicate
     */
    std::unordered_map<QString, int> tokenCount;
    for (const auto &token : m_currentTokens)
    {
        tokenCount[token]++;
    }

    QString maxKey;
    int     maxCount = 0;
    for (const auto &[key, count] : tokenCount)
    {
        if (count > maxCount)
        {
            maxCount = count;
            maxKey   = key;
        }
    }

    if (maxCount == 4)
    {
        clearAllTokens();
    }
    else if (maxCount == 3 && !m_threeTokensSameChanged)
    {
        // qDebug() << "Game: There are 3 same tokens.";
        m_threeTokensSame = maxKey;
        m_board->enableReplaceDuplicateButton();
    }
}

// implementirano u onReplaceDuplicateButtonClicked
// void Game::clearDuplicateTokens() {
// /* 2
//  * draw 3 new tokens from allTokens
//  * replace currentToken == threeTokensSame with new token
//  * return 3 old tokens to allTokens
//  * shuffle allTokens
//  * threeTokensSameChanged = true
//  * threeTokensSame = ""
//  * if currentTokens are same -> clearAllTokens()
// */

void Game::clearAllTokens()
{
    /* 3
     * draw 4 new tokens from allTokens
     * while new tokens are same return them and draw 4 new ones
     * replace currentTokens with new tokens
     * return old tokens to allTokens
     * shuffle allTokens
     * display change
     * if threeTokensSameChanged == false
     *       -> checkDuplicateTokens()
     */
    QVector<QString> oldTokens;
    QVector<QString> newTokens;

    for (int i = 0; i < 4 && !m_allTokens.empty(); i++)
    {
        QString newToken = m_allTokens.back();
        m_allTokens.pop_back();
        oldTokens.push_back(m_currentTokens[i]);
        newTokens.push_back(newToken);

        m_currentTokens[i] = newToken;
        m_currentBoardTokens[i]->displayTokenImage(newToken);
        m_currentBoardTokens[i]->setAnimal(newToken);
    }

    emit tokensReplaced(newTokens);

    for (auto &t : oldTokens)
    {
        m_allTokens.push_back(t);
    }
    SetupGame::shuffleTokens(m_allTokens);
    emit tokensShuffled(m_allTokens);

    checkDuplicateTokens();
}

void Game::removeSoloTilesAndTokens()
{
    /* 4
     * generate random number between 0 and 3
     * remove from currentTiles and currentTokens one Tile and one Token
     * processTurnEnd()
     */
    int randomIndex = rand() % 4;

    Tile newTile;
    if (!m_allTiles.empty())
    {
        newTile = m_allTiles.back();
        m_allTiles.pop_back();
        m_currentTiles[randomIndex] = newTile;
    }

    m_currentHexagons[randomIndex]->setTileData(newTile.tileNumber(), true, false, "",
                                                newTile.animals(), newTile.habitats(),
                                                newTile.rotation());

    QString newToken;
    if (!m_allTokens.empty())
    {
        newToken = m_allTokens.back();
        m_allTokens.pop_back();
        m_currentTokens[randomIndex] = newToken;
    }

    m_currentBoardTokens[randomIndex]->displayTokenImage(newToken);
}

void Game::drawNewTile()
{
    // 5
    // in currentTiles find the Tile that is missing and draw a new one

    Tile newTile;
    if (!m_allTiles.empty())
    {
        newTile = m_allTiles.back();
        m_allTiles.pop_back();
        m_currentTiles[m_currentSelectedTileIndex] = newTile;
    }
    m_currentHexagons[m_currentSelectedTileIndex]->setTileData(
        newTile.tileNumber(), true, false, "", newTile.animals(), newTile.habitats(),
        newTile.rotation());
}

void Game::drawNewToken()
{
    // 6
    // in currentToken find the Token that is missing and draw a new one

    QString newToken;
    if (!m_allTokens.empty())
    {
        newToken = m_allTokens.back();
        m_allTokens.pop_back();
        m_currentTokens[m_currentSelectedTokenIndex] = newToken;
    }

    m_currentBoardTokens[m_currentSelectedTokenIndex]->setAnimal(newToken);
    m_currentBoardTokens[m_currentSelectedTokenIndex]->displayTokenImage(newToken);
}

void Game::processTurnEnd()
{
    /* 7
     * if playerOrder[3] == currentPlayer
     *      -> currentPlayer = playerOrder[0]
     *      -> turnsLeft--
     *      -> if turnsLeft == 0
     *          -> calculateScore(playerOrder)
     *          -> display player names and points in new window
     *          -> end game
     * else
     *      -> currentPlayer = next player in playerOrder
     *
     * if placedTokenTile has only one habitat -> player pinecone number++
     *
     * drawNewTile()
     * drawNewToken()
     * display changes
     * processTurnStart()
     */

    m_turn->setPlayerId(m_currentPlayer->playerId());

    removeSelectedBorders();
    m_lastPlacedTile       = nullptr;
    m_currentSelectedToken = nullptr;
    m_board->enableFreeChoiceButton();
    m_board->enableReplaceTokensButton();
    m_board->disableForceEndTurn();
    m_board->getGrid()->setValidNeighbours(m_lastPlacedHexagon->getTileData()->getRow(),
                                           m_lastPlacedHexagon->getTileData()->getCol());
    Hexagon *lastPlacedHexagon = m_lastPlacedHexagon;
    m_lastPlacedHexagon        = nullptr;

    if (m_placedTokenTile != nullptr &&
        m_placedTokenTile->getTileData()->getHabitats().length() == 1)
    {
        m_currentPlayer->setPineconeNumber(m_currentPlayer->pineconeNumber() + 1);
        m_board->enablePineconeButton();
        m_board->getPineconeText()->setText(QString::number(m_currentPlayer->pineconeNumber()));
    }

    // if(m_playerOrder.last() == m_currentPlayer){
    //     m_currentPlayer = m_playerOrder[0];
    //     m_turnsLeft--;
    //     m_board->getTurnsLeftLabel()->setText("Turns left:  " +
    //     QString::number(m_turnsLeft)); if(m_turnsLeft == 0){
    //         m_currentPlayer->hexagonGrid()->setValidNeighbours(lastPlacedHexagon->getTileData()->getRow(),
    //         lastPlacedHexagon->getTileData()->getCol()); showResults();
    //         m_board->enableScoreButton();
    //         return;
    //         //end game
    //     }
    // }

    // else{
    //     int index = m_playerOrder.indexOf(m_currentPlayer);
    //     m_currentPlayer = m_playerOrder[index+1];
    // }

    drawNewTile();

    m_turn->setPlacedToken(m_currentTokens[m_currentSelectedTokenIndex]);

    // qDebug() << "My tokens before drawing:";
    for (int i = 0; i < m_currentTokens.length(); i++)
    {
        // qDebug() << "    " << m_currentTokens[i];
    }

    drawNewToken();

    if (m_singleplayer)
    {
        removeSoloTilesAndTokens();
    }

    m_turn->setNewTile(m_currentHexagons[m_currentSelectedTileIndex]->getTileData());
    m_turn->setNewToken(m_currentTokens[m_currentSelectedTokenIndex]);

    m_turn->setSelectedTileIndex(m_currentSelectedTileIndex);
    m_turn->setSelectedTokenIndex(m_currentSelectedTokenIndex);

    m_turnsLeft--;
    m_board->getTurnsLeftLabel()->setText("Turns left:  " + QString::number(m_turnsLeft));

    // qDebug() << "My end turn tokens:";
    for (int i = 0; i < m_currentTokens.length(); i++)
    {
        // qDebug() << "    " << m_currentTokens[i];
    }

    if (!m_singleplayer)
    {
        // qDebug() << "Game: turn emitted!";
        m_board->lock();
        m_currentPlayer->setMyTurn(false);
        emit nextTurn(*m_turn);
    }
    else
    {
        m_currentPlayer->setMyTurn(true);
        processTurnStart();
    }

    if (m_turnsLeft == 0)
    {
        m_currentPlayer->hexagonGrid()->setValidNeighbours(
            lastPlacedHexagon->getTileData()->getRow(), lastPlacedHexagon->getTileData()->getCol());
        m_board->showGrid(m_currentPlayer->hexagonGrid());
        if (m_singleplayer || m_currentPlayer->getPlayerId() ==
                                  m_playerOrder[m_playerOrder.size() - 1]->getPlayerId())
        {
            calculateAndShowResults();
            m_board->enableScoreButton();
            m_board->lock();
        }
        if (!m_singleplayer && m_currentPlayer->getPlayerId() ==
                                   m_playerOrder[m_playerOrder.size() - 1]->getPlayerId())
        {
            // TODO: poslati poruku serveru da je kraj partije da bi on obavestio
            // ostale igrace
        }
        return;
    }
}

void Game::calculateAndShowResults()
{
    QVector<QPair<Player *, QVector<int>>> results;
    for (auto &player : m_playerOrder)
    {
        QVector<int> playerScores;
        Scoring      scoring(*player);
        auto         animalScores  = scoring.playerAnimalScore();
        auto         habitatScores = scoring.playerHabitatScores();

        for (const auto &animalScore : animalScores)
        {
            playerScores.push_back(animalScore.second);
        }
        for (const auto &habitatScore : habitatScores)
        {
            playerScores.push_back(habitatScore.second);
        }
        results.append(qMakePair(player, playerScores));
    }
    auto *window = new resultsWindow();
    window->populateResults(results);
    window->show();
}

void Game::processOpponentMove(const Turn &turn)
{
    // qDebug() << "TURN INDEX: " << turn.getSelectedTileIndex();
    m_allTiles.pop_back();
    const QList<Hexagon *> &hexagons = m_board->getCurrentHexagons();
    Hexagon                *newTile  = hexagons[turn.getSelectedTileIndex()];
    if (newTile)
    {
        newTile->setTileData(*turn.getNewTile());
        newTile->getTileData()->setIndex(turn.getSelectedTileIndex());
    }

    m_currentTokens[turn.getSelectedTokenIndex()] = turn.getNewToken();
    m_currentBoardTokens[turn.getSelectedTokenIndex()]->displayTokenImage(turn.getNewToken());
    m_currentBoardTokens[turn.getSelectedTokenIndex()]->setAnimal(turn.getNewToken());

    Player                     *player = m_playerOrder[turn.getPlayerId()];
    QVector<QVector<Hexagon *>> tiles  = player->hexagonGrid()->getTiles();

    tiles[turn.getPlacedTileData()->getRow()][turn.getPlacedTileData()->getCol()]->setTileData(
        *turn.getPlacedTileData());
    player->hexagonGrid()->setValidNeighbours(turn.getPlacedTileData()->getRow(),
                                              turn.getPlacedTileData()->getCol());

    tiles[turn.getPlacedTokenTileData()->getRow()][turn.getPlacedTokenTileData()->getCol()]
        ->setTileData(*turn.getPlacedTokenTileData());

    if (m_currentPlayer->getPlayerId() == (turn.getPlayerId() + 1) % numPlayers)
    {
        m_currentPlayer->setMyTurn(true);
        m_board->unlock();
        emit turnStart();
        processTurnStart();
    }
}

void Game::changeTokens(const QVector<QString> &newTokens)
{
    // qDebug() << "Game: Changing Tokens!";

    for (int i = 0; i < newTokens.length(); i++)
    {
        // qDebug() << "    " << newTokens[i];
        m_currentTokens[i] = newTokens[i];
        m_currentBoardTokens[i]->displayTokenImage(newTokens[i]);
        m_currentBoardTokens[i]->setAnimal(newTokens[i]);
    }
}

void Game::onReplaceDuplicateButtonClicked()
{
    // qDebug() << "ReplaceDuplicateButtonClicked";

    if (m_threeTokensSame.isEmpty())
    {
        return;
    }

    removeSelectedBorders();

    QVector<QString> oldTokens;
    QVector<QString> newTokens;
    for (int i = 0; i < m_currentTokens.size(); i++)
    {
        if (m_currentTokens[i] == m_threeTokensSame)
        {
            QString newToken = m_allTokens.back();
            m_allTokens.pop_back();
            oldTokens.push_back(m_currentTokens[i]);
            newTokens.push_back(newToken);

            m_currentTokens[i] = newToken;
            m_currentBoardTokens[i]->displayTokenImage(newToken);
            m_currentBoardTokens[i]->setAnimal(newToken);
        }
        else
        {
            newTokens.push_back(m_currentTokens[i]);
        }
    }

    m_threeTokensSameChanged = true;
    m_threeTokensSame.clear();

    for (auto &t : oldTokens)
    {
        m_allTokens.push_back(t);
    }

    // qDebug() << "Replaced tokens:";
    for (int i = 0; i < newTokens.length(); i++)
    {
        // qDebug() << "    " << newTokens[i];
    }

    if (std::adjacent_find(m_currentTokens.begin(), m_currentTokens.end(), std::not_equal_to<>()) ==
        m_currentTokens.end())
    {
        // u ovo vreme mora biti postavljen m_threeTokensSameChanged da ne bi
        // beskonacno funkcije pozivale jedna drugu
        clearAllTokens();
    }
    else
    {
        emit duplicateReplaced(newTokens);

        SetupGame::shuffleTokens(m_allTokens);
        emit tokensShuffled(m_allTokens);
    }

    m_board->disableReplaceDuplicateButton();
}

auto Game::currentTokens() const -> QVector<QString>
{
    return m_currentTokens;
}

void Game::onCancelButtonClicked()
{
    // qDebug() << "CANCEL: " << m_currentSelectedTileIndex;
    removeSelectedBorders();
    TileData *tileData = m_lastPlacedHexagon->getTileData();
    m_currentPlayer->hexagonGrid()->getTiles()[tileData->getRow()][tileData->getCol()]->setTileData(
        0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
    m_currentHexagons[m_currentSelectedTileIndex]->setTileData(
        tileData->getId(), true, false, "", tileData->getAnimals(), tileData->getHabitats(),
        tileData->getRotation());
    m_lastPlacedHexagon->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
    m_lastPlacedHexagon = nullptr;
    m_lastPlacedTile    = nullptr;
    m_board->disableCancelButton();
    m_board->disableConfirmButton();
    m_board->disablegetRotateClockwiseButton();
    m_board->disableRotateCounterClockwiseButton();
}

void Game::onConfirmButtonClicked()
{
    removeSelectedBorders();
    m_lastPlacedTile       = nullptr;
    m_confirmButtonClicked = true;
    m_board->getUsePineconeButton()->setEnabled(false);
    m_board->disableFreeChoiceButton();
    m_board->enableUndoButton();
    m_board->disableCancelButton();
    m_board->disableConfirmButton();
    m_board->disablegetRotateClockwiseButton();
    m_board->disableRotateCounterClockwiseButton();
    if (m_currentPlayerUsedPineconeChooseAny)
    {
        for (int i = 0; i < m_board->getCurrentTokens().size(); i++)
        {
            m_board->enableTokenButton(i);
        }
    }
    else
    {
        m_board->enableTokenButton(m_currentSelectedTileIndex);
    }
}

void Game::onRotateCounterClockwiseButtonClicked()
{
    if (m_lastPlacedHexagon != nullptr && m_lastPlacedTile != nullptr)
    {
        TileData *info = m_lastPlacedHexagon->getTileData();
        int       rot  = info->getRotation();
        rot -= 60;
        if (rot < 0)
        {
            rot += 360;
        }

        m_lastPlacedHexagon->setTileData(info->getId(), info->getPlacedTile(), info->getIsValid(),
                                         info->getPlacedToken(), info->getAnimals(),
                                         info->getHabitats(),
                                         rot); // Ažuriraj rotaciju pločice
        m_turn->setPlacedTileData(m_lastPlacedHexagon->getTileData());
    }
}

void Game::onRotateClockwiseButtonClicked()
{
    if (m_lastPlacedHexagon != nullptr && m_lastPlacedTile != nullptr)
    {
        TileData *info = m_lastPlacedHexagon->getTileData();
        int       rot  = info->getRotation();
        rot += 60;
        if (rot >= 360)
        {
            rot -= 360;
        }

        m_lastPlacedHexagon->setTileData(info->getId(), info->getPlacedTile(), info->getIsValid(),
                                         info->getPlacedToken(), info->getAnimals(),
                                         info->getHabitats(),
                                         rot); // Ažuriraj rotaciju pločice
        m_turn->setPlacedTileData(m_lastPlacedHexagon->getTileData());
    }
}

void Game::onScoreButtonClicked()
{
    calculateAndShowResults();
}

void Game::onUndoButtonClicked()
{
    // qDebug() << "UNDO: " << m_currentSelectedTileIndex;
    removeSelectedBorders();
    m_board->getUsePineconeButton()->setEnabled(true);
    m_board->enableFreeChoiceButton();
    m_board->disableForceEndTurn();
    m_confirmButtonClicked = false;
    TileData *tileData     = m_lastPlacedHexagon->getTileData();
    m_currentHexagons[m_currentSelectedTileIndex]->setTileData(
        tileData->getId(), true, false, "", tileData->getAnimals(), tileData->getHabitats(),
        tileData->getRotation());
    m_lastPlacedHexagon->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
    m_lastPlacedHexagon = nullptr;
    if (m_currentPlayerUsedPineconeChooseAny)
    {
        for (int i = 0; i < m_board->getCurrentTokens().size(); i++)
        {
            m_board->disableTokenButton(i);
        }
        m_currentPlayerUsedPineconeChooseAny = false;
        m_currentPlayer->setPineconeNumber(m_currentPlayer->pineconeNumber() + 1);
        m_board->getPineconeText()->setText(QString::number(m_currentPlayer->pineconeNumber()));
    }
    else
    {
        m_board->disableTokenButton(m_currentSelectedTileIndex);
    }
    m_board->disableUndoButton();
}

void Game::onRulesButtonClicked()
{
    QUrl url("https://drive.google.com/file/d/1fY8-__M2f0QSxvBi0P2oycG6F0l1yJiI/view");
    if (!QDesktopServices::openUrl(url))
    {
        // qDebug() << "Failed to open PDF.";
    }
}

void Game::onRightArrowButtonClicked()
{
    m_board->setCurrentPlayer(
        m_playerOrder[(m_board->getCurrentPlayer()->getPlayerId() + 1) % numPlayers]);
    processArrowClick();
}

void Game::onLeftArrowButtonClicked()
{
    m_board->setCurrentPlayer(
        m_playerOrder[(m_board->getCurrentPlayer()->getPlayerId() - 1 + numPlayers) % numPlayers]);
    processArrowClick();
}

void Game::processArrowClick()
{
    m_board->updateCurrentPlayerLabel();
    m_board->showGrid(m_board->getCurrentPlayer()->hexagonGrid());
    if (m_currentPlayer->getPlayerId() != m_board->getCurrentPlayer()->getPlayerId())
    {
        m_board->lock();
        removeSelectedBorders();
        m_currentSelectedTile  = nullptr;
        m_currentSelectedToken = nullptr;
    }
    else if (m_currentPlayer->myTurn())
        m_board->unlock();
}

void Game::onForceEndTurnButtonClicked()
{
    m_placedTokenTile = nullptr;
    m_board->disableUndoButton();
    if (m_currentPlayerUsedPineconeChooseAny)
    {
        for (int i = 0; i < m_board->getCurrentTokens().size(); i++)
        {
            m_board->disableTokenButton(i);
        }
    }
    else
    {
        m_board->disableTokenButton(m_currentSelectedTileIndex);
    }
    processTurnEnd();
}

void Game::onHexagonClicked(Hexagon *hexagon)
{
    // qDebug() << "HEXAGON: " << m_currentSelectedTileIndex;
    TileData *tileData = hexagon->getTileData();
    int       row      = tileData->getRow();
    int       col      = tileData->getCol();

    if (m_currentSelectedTile != nullptr && !tileData->getPlacedTile() && tileData->getIsValid())
    {
        hexagon->setTileData(
            m_currentSelectedTile->getId(), true, false, "", m_currentSelectedTile->getAnimals(),
            m_currentSelectedTile->getHabitats(), m_currentSelectedTile->getRotation());
        m_currentPlayer->hexagonGrid()->getTiles()[row][col]->setTileData(
            m_currentSelectedTile->getId(), true, false, "", m_currentSelectedTile->getAnimals(),
            m_currentSelectedTile->getHabitats(), m_currentSelectedTile->getRotation());
        m_lastPlacedTile      = hexagon->getTileData();
        m_currentSelectedTile = nullptr;
        m_currentHexagons[m_currentSelectedTileIndex]->setTileData(
            0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
        m_lastPlacedHexagon = hexagon;
        m_turn->setPlacedTileData(hexagon->getTileData());
        m_turn->setSelectedTileIndex(m_currentSelectedTileIndex);
        m_board->enableCancelButton();
        m_board->enableConfirmButton();
        m_board->enablegetRotateClockwiseButton();
        m_board->enableRotateCounterClockwiseButton();
    }
    else if (m_lastPlacedTile != nullptr && m_currentSelectedToken == "" &&
             !tileData->getPlacedTile() && tileData->getIsValid())
    {
        hexagon->setTileData(m_lastPlacedTile->getId(), true, false, "",
                             m_lastPlacedTile->getAnimals(), m_lastPlacedTile->getHabitats(),
                             m_lastPlacedTile->getRotation());
        m_currentPlayer->hexagonGrid()->getTiles()[row][col]->setTileData(
            m_lastPlacedTile->getId(), true, false, "", m_lastPlacedTile->getAnimals(),
            m_lastPlacedTile->getHabitats(), m_lastPlacedTile->getRotation());
        m_lastPlacedHexagon->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(),
                                         0);
        m_currentPlayer->hexagonGrid()
            ->getTiles()[m_lastPlacedHexagon->getTileData()->getRow()]
                        [m_lastPlacedHexagon->getTileData()->getCol()]
            ->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
        m_lastPlacedHexagon = hexagon;
        m_lastPlacedTile    = m_lastPlacedHexagon->getTileData();
        m_turn->setPlacedTileData(m_lastPlacedTile);
        m_turn->setSelectedTileIndex(m_currentSelectedTileIndex);
    }
    else if (m_currentSelectedToken != "" && tileData->getPlacedTile() &&
             tileData->getPlacedToken() == "" &&
             tileData->getAnimals().contains(m_currentSelectedToken))
    {
        hexagon->setTileData(tileData->getId(), true, false, m_currentSelectedToken,
                             tileData->getAnimals(), tileData->getHabitats(),
                             tileData->getRotation());
        m_currentPlayer->hexagonGrid()->getTiles()[row][col]->setTileData(
            tileData->getId(), true, false, m_currentSelectedToken, tileData->getAnimals(),
            tileData->getHabitats(), tileData->getRotation());
        m_placedTokenTile = hexagon;
        m_turn->setPlacedTokenTileData(hexagon->getTileData());
        m_turn->setSelectedTokenIndex(m_currentSelectedTokenIndex);
        m_board->disableUndoButton();
        m_board->disableTokenButton(m_currentSelectedTokenIndex);
        processTurnEnd();
    }
}

void Game::onCurrentHexagonClicked(Hexagon *hexagon)
{
    removeSelectedBorders();
    if (m_lastPlacedHexagon == nullptr && !m_confirmButtonClicked)
    {
        hexagon->setPen(QPen(QColor(0, 206, 209), 5));
        m_currentSelectedTile = hexagon->getTileData();
        m_turn->setNewTile(m_currentSelectedTile);
        m_currentSelectedTileIndex = m_currentSelectedTile->getIndex();
        m_turn->setSelectedTileIndex(m_currentSelectedTileIndex);
        // qDebug() << "CURRENT HEXAGON: " << m_currentSelectedTileIndex;
    }
}

void Game::onCurrentTokenClicked(Token *token)
{
    removeSelectedBorders();
    // m_turn->setPlacedToken(token->animal());
    // m_turn->setSelectedTokenIndex(token->getIndex());
    m_currentSelectedToken      = m_currentTokens[token->getIndex()];
    m_currentSelectedTokenIndex = token->getIndex();
    m_board->enableForceEndTurn();
    m_currentBoardTokens[m_currentSelectedTokenIndex]->setPen(QPen(QColor(0, 206, 209), 5));
}

void Game::onFreeChoiceButtonClicked()
{
    m_board->getPineconeDialog()->close();
    if ((m_currentPlayer->pineconeNumber() > 0) && (m_currentPlayerUsedPineconeChooseAny == false))
    {
        m_currentPlayerUsedPineconeChooseAny = true;
        m_currentPlayer->setPineconeNumber(m_currentPlayer->pineconeNumber() - 1);
        m_board->getPineconeText()->setText(QString::number(m_currentPlayer->pineconeNumber()));
        if (m_currentPlayer->pineconeNumber() == 0)
        {
            m_board->disablePineconeButton();
        }
    }
    else
    {
        // qDebug() << "Free choice not allowed.";
    }
}

void Game::onReplaceTokensButtonClicked()
{
    m_board->getPineconeDialog()->close();

    if ((m_currentPlayer->pineconeNumber() > 0))
    {
        m_currentPlayerUsedPineconeClearAllTokens = true;
        clearAllTokens();
        m_currentPlayer->setPineconeNumber(m_currentPlayer->pineconeNumber() - 1);
        m_board->getPineconeText()->setText(QString::number(m_currentPlayer->pineconeNumber()));
        if (m_currentPlayer->pineconeNumber() == 0)
        {
            m_board->disablePineconeButton();
        }

        QVector<QString> newTokens;
        for (auto &m_currentBoardToken : m_currentBoardTokens)
        {
            newTokens.append(m_currentBoardToken->animal());
        }
        emit tokensReplaced(newTokens);
    }
    else
    {
        // qDebug() << "Replace Tokens not allowed.";
    }
}

void Game::setAllTokens(const QVector<QString> &newAllTokens)
{
    // qDebug() << "Token bag updated!";
    m_allTokens = newAllTokens;
}

void Game::setCurrentPlayer(Player *newCurrentPlayer)
{
    m_currentPlayer = newCurrentPlayer;
}

auto Game::playerOrder() const -> QVector<Player *>
{
    return m_playerOrder;
}

auto Game::board() const -> Board *
{
    return m_board;
}

auto Game::currentTiles() const -> QVector<Tile>
{
    return m_currentTiles;
}

void Game::removeSelectedBorders()
{
    for (auto &h : m_currentHexagons)
        h->setPen(QPen(Qt::black));
    for (auto &t : m_currentBoardTokens)
        t->setPen(QPen(Qt::black));
}
