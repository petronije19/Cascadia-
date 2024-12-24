#pragma once
#ifndef GAME_H
#define GAME_H

#include "setupGame.h"
#include "board.h"
#include "player.h"
#include "gameGui.h"

class Game : public QObject{
    Q_OBJECT
public:
    Game(std::vector<Tile> currentTiles,
         std::vector<Tile> allTiles,
         std::vector<std::string> currentTokens,
         std::vector<std::string> allTokens,
         Board* board,
         QVector<Player*> allPlayers
        );

    void processTurnStart();

    void checkDuplicateTokens();
    void clearDuplicateTokens();
    void clearAllTokens();
    void enableReplaceDuplicate();

    void removeSoloTilesAndTokens();    //singleplayer
    void showResults();

    /* Buttons
     * click one of currentTiles -> check if lastPlacedTile is None
     *                                      -> update currentSelectedTile
     *                                      -> update currentSelectedTileIndex
     *
     * click one of hexgrid space -> check if currentSelectedTile is not None
     *                                      -> check if space is empty
     *                                              -> check isValid Flag
     *                                                  -> place currentSelectedTile on that hexgrid space
     *                                                  -> update lastPlacedTile
     *                                                  -> enable confirm button
     *                                                  -> enable rotateClockwise button
     *                                                  -> enable rotateCounterClockwise button
     *                                                  -> set currentSelectedTile to None
     *
     *                            -> else if lastPlacedTile is not None and currentSelectedToken is None
     *                                      -> check if space is empty
     *                                              -> check isValid Flag
     *                                                  -> move lastPlacedTile to clicked hexgrid space
     *                                                  -> update lastPlacedTile
     *
     *                            -> else if currentSelectedToken is not None
     *                                      -> check if space is not empty
     *                                              -> check if space doesn't have token
     *                                                      -> check if space allowes currentSelectedToken to be placed
     *                                                              -> place currentSelectedToken on that hexgrid space
     *                                                              -> update placedTokenTile
     *                                                              -> disable undo button
     *                                                              -> set lastPlacedTile to None
     *                                                              -> set currentSelectedToken to None
     *                                                              -> processEndTurn()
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
     *                          -> display 2 new buttons (Clear All Tokens, Choose Any Tokens)
     *
     * click Clear All Tokens -> if currentPlayerUsedPineconeClearAllTokens == false
     *                              -> clearAllTokens()
     *                              -> currentPlayerUsedPineconeClearAllTokens = true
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

    // void updateAllPlacedTiles(Tile);
    // void updateAllPlacedTokens(std::string);

    // void updateCurrentTiles(Tile);
    // void updateCurrentTokens(std::string);

    void drawNewTile();
    void drawNewToken();

    void processTurnEnd();
    void calculateScore();
    //Player getWinner();

    std::vector<Tile> currentTiles() const;

    Board *board() const;

    std::vector<std::string> currentTokens() const;

    QVector<Player*> playerOrder() const;
    //void onFreeChoiceButtonClicked();


public slots:
    void onReplaceDuplicateButtonClicked();
    void onUsePineconeButtonClicked();
    void onCancelButtonClicked();
    void onConfirmButtonClicked();
    void onRotateCounterClockwiseButtonClicked();
    void onRotateClockwiseButtonClicked();
    void onLeftArrowButtonClicked();
    void onUndoButtonClicked();
    void onRulesButtonClicked();
    void onRightArrowButtonClicked();
    void onHexagonClicked(Hexagon* hexagon);
    void onCurrentHexagonClicked(Hexagon* hexagon);
    void onCurrentTokenClicked(Token* token);
    void onFreeChoiceButtonClicked();
    void onReplaceTokensButtonClicked();

private:
    Board* m_board;
    int m_turnsLeft;
    QVector<Player*> m_playerOrder;
    Player* m_currentPlayer;
    std::vector<Tile> m_currentTiles;
    std::vector<Tile> m_allTiles;
    std::vector<std::string> m_currentTokens;
    std::vector<std::string> m_allTokens;
    QVector<Hexagon*> m_currentHexagons;
    QVector<Token*> m_currentHexagonTokens;
    TileData* m_lastPlacedTile;
    TileData* m_currentSelectedTile;
    int m_currentSelectedTileIndex;
    QString m_currentSelectedToken;
    int m_currentSelectedTokenIndex;
    Hexagon* m_placedTokenTile;
    Hexagon* m_lastPlacedHexagon;
    std::string m_threeTokensSame;
    bool m_singleplayer;
    bool m_confirmButtonClicked;
    bool m_threeTokensSameChanged;
    //bool m_allTokensSame;
    bool m_currentPlayerUsedPineconeChooseAny;
    bool m_currentPlayerUsedPineconeClearAllTokens;
    QVector<TileData*> m_allPlacedTiles;
    QVector<QString> m_allPlacedTokens;

    void removeSelectedBorders();
};

#endif // GAME_H
