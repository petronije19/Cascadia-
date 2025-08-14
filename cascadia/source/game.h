#pragma once
#ifndef GAME_H
#define GAME_H

#include "board.h"
#include "gameGui.h"
#include "player.h"
#include "tile.h"
#include "turn.h"

class Game : public QObject
{
    Q_OBJECT
  public:
    Game(QVector<Tile> currentTiles, QVector<Tile> allTiles, QVector<QString> currentTokens,
         QVector<QString> allTokens, Board *board, QVector<Player *> allPlayers);
    ~Game();

    void processTurnStart();

    void checkDuplicateTokens();
    // void clearDuplicateTokens();
    void clearAllTokens();

    void removeSoloTilesAndTokens(); // singleplayer
    void calculateAndShowResults();

    /* Buttons
     * click one of currentTiles -> check if lastPlacedTile is None
     *                                      -> update currentSelectedTile
     *                                      -> update currentSelectedTileIndex
     *
     * click one of hexgrid space -> check if currentSelectedTile is not None
     *                                      -> check if space is empty
     *                                              -> check isValid Flag
     *                                                  -> place
     * currentSelectedTile on that hexgrid space
     *                                                  -> update lastPlacedTile
     *                                                  -> enable confirm button
     *                                                  -> enable rotateClockwise
     * button
     *                                                  -> enable
     * rotateCounterClockwise button
     *                                                  -> set currentSelectedTile
     * to None
     *
     *                            -> else if lastPlacedTile is not None and
     * currentSelectedToken is None
     *                                      -> check if space is empty
     *                                              -> check isValid Flag
     *                                                  -> move lastPlacedTile to
     * clicked hexgrid space
     *                                                  -> update lastPlacedTile
     *
     *                            -> else if currentSelectedToken is not None
     *                                      -> check if space is not empty
     *                                              -> check if space doesn't have
     * token
     *                                                      -> check if space
     * allowes currentSelectedToken to be placed
     *                                                              -> place
     * currentSelectedToken on that hexgrid space
     *                                                              -> update
     * placedTokenTile
     *                                                              -> disable
     * undo button
     *                                                              -> set
     * lastPlacedTile to None
     *                                                              -> set
     * currentSelectedToken to None
     *                                                              ->
     * processEndTurn()
     *
     * click one of currentTokens -> check if unlocked
     *                                  -> update currentSelectedToken
     *
     * click confirm button -> enable undo button
     *                      -> disable confirm button
     *                      -> disable rotateClockwise button
     *                      -> disable rotateCounterClockwise button
     *                      -> check currentPlayerUsedPineconeChooseAny
     *                          -> unlock appropriate token button(enable click)
     *
     * click undo -> remove lastPlacedTile from the board
     *            -> lastPlacedTile = None
     *            -> lock appropriate token button(disable click)
     *            -> disable undo
     *
     * click rules -> open rules.pdf
     *
     * click left -> display left players screen
     *
     * click right -> display right players screen
     *
     * click Use Pinecone -> check current player pinecone number > 0
     *                          -> display 2 new buttons (Clear All Tokens, Choose
     * Any Tokens)
     *
     * click Clear All Tokens -> if currentPlayerUsedPineconeClearAllTokens ==
     * false
     *                              -> clearAllTokens()
     *                              -> currentPlayerUsedPineconeClearAllTokens =
     * true
     *                              -> current player pinecone number - 1
     *                              -> display change
     *
     * click Choose Any Token -> if currentPlayerUsedPineconeChooseAny == false
     *                              -> currentPlayerUsedPineconeChooseAny = true
     *                              -> current player pinecone number - 1
     *
     * click Replace Duplicate -> clearDuplicateTokens()
     *                         -> display change
     *                         -> disable Replace Duplicate button
     */

    void drawNewTile();
    void drawNewToken();

    void processTurnEnd();

    void processOpponentMove(const Turn &turn);
    void changeTokens(const QVector<QString> &newTokens);

    QVector<Tile>     currentTiles() const;
    Board            *board() const;
    QVector<QString>  currentTokens() const;
    QVector<Player *> playerOrder() const;

    void setCurrentPlayer(Player *newCurrentPlayer);
    void setAllTokens(const QVector<QString> &newAllTokens);

  public slots:
    void onReplaceDuplicateButtonClicked();
    void onCancelButtonClicked();
    void onConfirmButtonClicked();
    void onRotateCounterClockwiseButtonClicked();
    void onRotateClockwiseButtonClicked();
    void onScoreButtonClicked();
    void onLeftArrowButtonClicked();
    void onUndoButtonClicked();
    void onRulesButtonClicked();
    void onRightArrowButtonClicked();
    void onForceEndTurnButtonClicked();
    void onHexagonClicked(Hexagon *hexagon);
    void onCurrentHexagonClicked(Hexagon *hexagon);
    void onCurrentTokenClicked(Token *token);
    void onFreeChoiceButtonClicked();
    void onReplaceTokensButtonClicked();

  signals:
    void nextTurn(const Turn &turn);
    void duplicateReplaced(const QVector<QString> &newTokens);
    void tokensReplaced(const QVector<QString> &newTokens);
    void tokensShuffled(const QVector<QString> &allTokens);
    void turnStart();

  private:
    Board             *m_board;
    int                m_turnsLeft;
    QVector<Player *>  m_playerOrder;
    int                numPlayers;
    Player            *m_currentPlayer;
    QVector<Tile>      m_currentTiles;
    QVector<Tile>      m_allTiles;
    QVector<QString>   m_currentTokens;
    QVector<QString>   m_allTokens;
    QVector<Hexagon *> m_currentHexagons;
    QVector<Token *>   m_currentBoardTokens;
    TileData          *m_lastPlacedTile;
    TileData          *m_currentSelectedTile;
    int                m_currentSelectedTileIndex;
    QString            m_currentSelectedToken;
    int                m_currentSelectedTokenIndex;
    Hexagon           *m_placedTokenTile;
    Hexagon           *m_lastPlacedHexagon;
    QString            m_threeTokensSame;
    bool               m_singleplayer;
    bool               m_confirmButtonClicked;
    bool               m_threeTokensSameChanged;
    bool               m_currentPlayerUsedPineconeChooseAny;
    bool               m_currentPlayerUsedPineconeClearAllTokens;
    Turn              *m_turn;

    void removeSelectedBorders();
    void processArrowClick();
    void finishGame();
};

#endif // GAME_H
