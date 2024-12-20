#include "gameGui.h"
#include "game.h"
#include "token.h"

GameGui::GameGui(Game *game, QObject* parent)
    : QObject(parent), m_game(game) {

    drawTiles();
    drawTokens();
}

void GameGui::setupUi() {

    QPushButton* replaceDuplicateButton = m_game->board()->getReplaceDuplicateButton();
    if(replaceDuplicateButton && m_game)
        QObject::connect(replaceDuplicateButton, &QPushButton::clicked, m_game, &Game::onReplaceDuplicateButtonClicked);

    QPushButton* usePineconeButton = m_game->board()->getUsePineconeButton();
    if(usePineconeButton && m_game)
        QObject::connect(usePineconeButton, &QPushButton::clicked, m_game, &Game::onUsePineconeButtonClicked);

    QPushButton* cancelButton = m_game->board()->getCancelButton();
    if(cancelButton && m_game)
        QObject::connect(cancelButton, &QPushButton::clicked, m_game, &Game::onCancelButtonClicked);

    QPushButton* confirmButton = m_game->board()->getConfirmButton();
    if(confirmButton && m_game)
        QObject::connect(confirmButton, &QPushButton::clicked, m_game, &Game::onConfirmButtonClicked);

    QPushButton* rotateCounterClockwiseButton = m_game->board()->getRotateCounterClockwiseButton();
    if(rotateCounterClockwiseButton && m_game)
        QObject::connect(rotateCounterClockwiseButton, &QPushButton::clicked, m_game, &Game::onRotateCounterClockwiseButtonClicked);

    QPushButton* rotateClockwiseButton = m_game->board()->getRotateClockwiseButton();
    if(rotateClockwiseButton && m_game)
        QObject::connect(rotateClockwiseButton, &QPushButton::clicked, m_game, &Game::onRotateClockwiseButtonClicked);

    QPushButton* leftArrowButton = m_game->board()->getLeftArrowButton();
    if (leftArrowButton && m_game) {
        QObject::connect(leftArrowButton, &QPushButton::clicked, m_game, &Game::onLeftArrowButtonClicked);
    }

    QPushButton* undoButton = m_game->board()->getUndoButton();
    if (undoButton && m_game) {
        QObject::connect(undoButton, &QPushButton::clicked, m_game, &Game::onUndoButtonClicked);
    }

    QPushButton* rulesButton = m_game->board()->getRulesButton();
    if (rulesButton && m_game) {
        QObject::connect(rulesButton, &QPushButton::clicked, m_game, &Game::onRulesButtonClicked);
    }

    QPushButton* rightArrowButton = m_game->board()->getRightArrowButton();
    if (rightArrowButton && m_game) {
        QObject::connect(rightArrowButton, &QPushButton::clicked, m_game, &Game::onRightArrowButtonClicked);
    }

    QPushButton* freeChoiceButton = m_game->board()->getFreeChoiceButton();
    if (freeChoiceButton && m_game) {
        QObject::connect(freeChoiceButton, &QPushButton::clicked, m_game, &Game::onFreeChoiceButtonClicked);
    }

    QPushButton* replaceTokensButton = m_game->board()->getReplaceTokensButton();
    if (replaceTokensButton && m_game) {
        QObject::connect(replaceTokensButton, &QPushButton::clicked, m_game, &Game::onReplaceTokensButtonClicked);
    }

    QVector<Player*> playerOrder = m_game->playerOrder();
    for(int i = 0; i < playerOrder.size(); i++){
        QVector<QVector<Hexagon*>> hexagons = playerOrder[i]->hexagonGrid()->getBoardTiles();
        for (auto& vecHex : hexagons) {
            for (auto* hex : vecHex) {
                //if(hex->getTileData()->getIsValid() || hex->getTileData()->getPlacedTile()){
                QObject::connect(hex, &Hexagon::hexagonClicked, m_game, &Game::onHexagonClicked);
                //}
            }
        }
    }

    QVector<Hexagon*> currentHexagons = m_game->board()->getCurrentHexagons();
    for(int i = 0; i < currentHexagons.size(); i++){
        QObject::connect(currentHexagons[i], &Hexagon::hexagonClicked, m_game, &Game::onCurrentHexagonClicked);
    }

    QVector<Token*> currentTokens = m_game->board()->getCurrentTokens();
    for(int i = 0; i < currentTokens.size(); i++){
        QObject::connect(currentTokens[i], &Token::tokenClicked, m_game, &Game::onCurrentTokenClicked);
    }
/*
    QPushButton* option2Button = m_game->board()->getOption2Button();
    if (option2Button && m_game) {
        QObject::connect(option2Button, &QPushButton::clicked, m_game, &Game::onOption2ButtonClicked);
    }
*/


}

void GameGui::drawTiles() {

    std::vector<Tile> tiles = m_game->currentTiles();
    QVector<Hexagon*> hexagons = m_game->board()->getCurrentHexagons();
    for(int i = 0; i < tiles.size(); i++) {
        hexagons[i]->setTileData(tiles[i].tileNumber(), true, false, "", tiles[i].animals(), tiles[i].habitats(), tiles[i].rotation());
        //qDebug() << tiles[i].tileNumber();
        // QString fileName = QString::number(tiles[i].tileNumber()) + ".png";
        // qDebug() << fileName;
        // if(tiles[i].habitats().size() == 2)
        //     fileName += "+" + tiles[i].habitats()[1];
        // fileName = "20.png";
        //hexagons[i]->setCurrentPixmap(QPixmap(":/resources/tiles with tokens/allTiles/" + fileName));
    }

}

void GameGui::drawTokens() {

    std::vector<std::string> animals = m_game->currentTokens();
    QVector<Token*> tokens = m_game->board()->getCurrentTokens();
    for(int i = 0; i < animals.size(); i++) {
        QString animal = QString::fromStdString(animals[i]);
        tokens[i]->displayTokenImage(animal);
    }
}
