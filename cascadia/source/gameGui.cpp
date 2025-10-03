#include "gameGui.h"
#include "game.h"
#include "token.h"
#include <QDebug>

GameGui::GameGui(Game *game, QObject* parent)
    : QObject(parent), m_game(game) {

    drawTiles();
    drawTokens();
}

void GameGui::setupUi() {

    QPushButton* replaceDuplicateButton = m_game->board()->getReplaceDuplicateButton();
    if (replaceDuplicateButton && m_game) {
      QObject::connect(replaceDuplicateButton, &QPushButton::clicked, m_game,
                       &Game::onReplaceDuplicateButtonClicked);
    }

    QPushButton* cancelButton = m_game->board()->getCancelButton();
    if (cancelButton && m_game) {
      QObject::connect(cancelButton, &QPushButton::clicked, m_game,
                       &Game::onCancelButtonClicked);
    }

    QPushButton* confirmButton = m_game->board()->getConfirmButton();
    if (confirmButton && m_game) {
      QObject::connect(confirmButton, &QPushButton::clicked, m_game,
                       &Game::onConfirmButtonClicked);
    }

    QPushButton* rotateCounterClockwiseButton = m_game->board()->getRotateCounterClockwiseButton();
    if (rotateCounterClockwiseButton && m_game) {
      QObject::connect(rotateCounterClockwiseButton, &QPushButton::clicked,
                       m_game, &Game::onRotateCounterClockwiseButtonClicked);
    }

    QPushButton* rotateClockwiseButton = m_game->board()->getRotateClockwiseButton();
    if (rotateClockwiseButton && m_game) {
      QObject::connect(rotateClockwiseButton, &QPushButton::clicked, m_game,
                       &Game::onRotateClockwiseButtonClicked);
    }

    QPushButton* scoreButton = m_game->board()->getScoreButton();
    if (scoreButton && m_game) {
      QObject::connect(scoreButton, &QPushButton::clicked, m_game,
                       &Game::onScoreButtonClicked);
    }

    QPushButton* leftArrowButton = m_game->board()->getLeftArrowButton();
    if (leftArrowButton && m_game) {
      QObject::connect(leftArrowButton, &QPushButton::clicked, m_game,
                       &Game::onLeftArrowButtonClicked);
    }

    QPushButton* undoButton = m_game->board()->getUndoButton();
    if (undoButton && m_game) {
      QObject::connect(undoButton, &QPushButton::clicked, m_game,
                       &Game::onUndoButtonClicked);
    }

    QPushButton* rulesButton = m_game->board()->getRulesButton();
    if (rulesButton && m_game) {
      QObject::connect(rulesButton, &QPushButton::clicked, m_game,
                       &Game::onRulesButtonClicked);
    }

    QPushButton* rightArrowButton = m_game->board()->getRightArrowButton();
    if (rightArrowButton && m_game) {
      QObject::connect(rightArrowButton, &QPushButton::clicked, m_game,
                       &Game::onRightArrowButtonClicked);
    }

    QPushButton* forceEndTurn = m_game->board()->getForceEndTurn();
    if (forceEndTurn && m_game) {
      QObject::connect(forceEndTurn, &QPushButton::clicked, m_game,
                       &Game::onForceEndTurnButtonClicked);
    }

    QPushButton* freeChoiceButton = m_game->board()->getFreeChoiceButton();
    if (freeChoiceButton && m_game) {
      QObject::connect(freeChoiceButton, &QPushButton::clicked, m_game,
                       &Game::onFreeChoiceButtonClicked);
    }

    QPushButton* replaceTokensButton = m_game->board()->getReplaceTokensButton();
    if (replaceTokensButton && m_game) {
      QObject::connect(replaceTokensButton, &QPushButton::clicked, m_game,
                       &Game::onReplaceTokensButtonClicked);
    }

    QVector<Player*> playerOrder = m_game->playerOrder();
    for(int i = 0; i < playerOrder.size(); i++) {
        //QVector<QVector<Hexagon*>> hexagons = playerOrder[i]->hexagonGrid()->getTiles();
        QVector<QVector<Hexagon*>> hexagons = m_game->board()->getGrid()->getTiles();
        for (auto &vecHex : hexagons) {
          for (auto *hex : vecHex) {
            QObject::connect(hex, &Hexagon::hexagonClicked, m_game,
                             &Game::onHexagonClicked);
          }
        }
    }

    QVector<Hexagon*> currentHexagons = m_game->board()->getCurrentHexagons();
    for (int i = 0; i < currentHexagons.size(); i++) {
      QObject::connect(currentHexagons[i], &Hexagon::hexagonClicked, m_game,
                       &Game::onCurrentHexagonClicked);
    }

    QVector<Token*> currentTokens = m_game->board()->getCurrentTokens();
    for (int i = 0; i < currentTokens.size(); i++) {
      QObject::connect(currentTokens[i], &Token::tokenClicked, m_game,
                       &Game::onCurrentTokenClicked);
    }
}

void GameGui::drawTiles() {

    QVector<Tile> tiles = m_game->currentTiles();
    QVector<Hexagon*> hexagons = m_game->board()->getCurrentHexagons();
    for (int i = 0; i < tiles.size(); i++) {
      hexagons[i]->setTileData(tiles[i].tileNumber(), true, false, "",
                               tiles[i].animals(), tiles[i].habitats(),
                               tiles[i].rotation());
    }
}

void GameGui::drawTokens() {

    QVector<QString> animals = m_game->currentTokens();
    QVector<Token*> tokens = m_game->board()->getCurrentTokens();
    for (int i = 0; i < animals.size(); i++) {
      tokens[i]->displayTokenImage(animals[i]);
    }
}
