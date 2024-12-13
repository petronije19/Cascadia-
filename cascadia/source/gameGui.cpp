#include "gameGui.h"
#include "game.h"

GameGui::GameGui(Game *game, QObject* parent)
    : QObject(parent), m_game(game) {

    drawTiles();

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

}

void GameGui::drawTiles() {
    std::vector<Tile> tiles = m_game->currentTiles();
    QVector<Hexagon*> hexagons = m_game->board()->getCurrentHexagons();
    for(int i = 0; i < tiles.size(); i++) {
        QString fileName = QString::number(tiles[i].tileNumber()) + ".png";
        // if(tiles[i].habitats().size() == 2)
        //     fileName += "+" + tiles[i].habitats()[1];
        // fileName = "20.png";
        hexagons[i]->setCurrentPixmap(QPixmap(":/resources/tiles with tokens/allTiles/" + fileName));
    }
}
