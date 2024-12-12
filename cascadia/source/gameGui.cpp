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
}

void GameGui::drawTiles() {

    std::vector<Tile> tiles = m_game->currentTiles();
    QVector<Hexagon*> hexagons = m_game->board()->getCurrentHexagons();
    for(int i = 0; i < tiles.size(); i++) {
        hexagons[i]->setTileData(101, true, false, "", tiles[i].animals(), tiles[i].habitats(), tiles[i].rotation());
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


