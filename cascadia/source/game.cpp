#include "game.h"
#include "setupGame.h"
#include <QDebug>
#include <QDesktopServices>


Game::Game(std::vector<Tile> currentTiles,
           std::vector<Tile> allTiles,
           std::vector<std::string> currentTokens,
           std::vector<std::string> allTokens,
           Board* board,
           QVector<Player*> allPlayers)
    : m_currentTiles(std::move(currentTiles)),
    m_allTiles(std::move(allTiles)),
    m_currentTokens(std::move(currentTokens)),
    m_allTokens(std::move(allTokens)),
    m_board(board) {
    m_playerOrder = allPlayers;
    m_currentHexagons = m_board->getCurrentHexagons();
    m_currentHexagonTokens = m_board->getCurrentTokens();
    m_currentSelectedTile = nullptr;
    m_lastPlacedTile = nullptr;
    m_lastPlacedHexagon = nullptr;
    m_currentSelectedToken = "";
    m_placedTokenTile = nullptr;
    m_turnsLeft = 7;
    m_currentPlayer = m_playerOrder[0];
    //m_currentPlayer->setPineconeNumber(5);

    m_board->setCurrentPlayer(m_currentPlayer);
    m_board->updateCurrentPlayerLabel();
    if(m_playerOrder.size() == 1){
        m_singleplayer = true;
    }
    else{
        m_singleplayer = false;
    }

    processTurnStart();

    //QObject::connect(board, &Board::replaceDuplicateButtonClicked, this, &Game::onReplaceDuplicateButtonClicked);
}

void Game::processTurnStart() {
    m_confirmButtonClicked = false;
    m_currentPlayerUsedPineconeChooseAny = false;
    m_currentPlayerUsedPineconeClearAllTokens = false;
    m_threeTokensSameChanged = false;
    checkDuplicateTokens();
}

void Game::checkDuplicateTokens() {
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

    std::unordered_map<std::string, int>tokenCount;
    for(const auto& token : m_currentTokens) {
        tokenCount[token]++;
    }

    std::string maxKey;
    int maxCount=0;
    for(const auto& [key, count] : tokenCount) {
        if(count>maxCount){
            maxCount=count;
            maxKey=key;
        }
    }
    if(maxCount == 4) {
        clearAllTokens();
    } else if(maxCount == 3 && !m_threeTokensSameChanged) {
        m_threeTokensSame=maxKey;
        m_board->enableReplaceDuplicateButton();
    }

}

void Game::clearDuplicateTokens() {
/* 2
 * draw 3 new tokens from allTokens
 * replace currentToken == threeTokensSame with new token
 * return 3 old tokens to allTokens
 * shuffle allTokens
 * threeTokensSameChanged = true
 * threeTokensSame = ""
 * if currentTokens are same -> clearAllTokens()
*/
    if (m_threeTokensSame.empty()) {
        return;
    }

    std::vector<std::string> oldTokens;
    for(int i = 0; i < 3 && !m_allTokens.empty(); ++i){
        if(m_currentTokens[i] == m_threeTokensSame){
            std::string newToken = m_allTokens.back();
            //qDebug() << newToken;
            m_allTokens.pop_back();
            oldTokens.push_back(m_currentTokens[i]);
            m_currentTokens[i] = newToken;
            m_currentHexagonTokens[i]->displayTokenImage(QString::fromStdString(newToken));
        }
    }

    // std::vector<std::string> newTokens;
    // for (int i = 0; i < 3 && !m_allTokens.empty(); ++i) {
    //     newTokens.push_back(m_allTokens.back());
    //     m_allTokens.pop_back();
    // }

    for (auto &t : oldTokens) {
        m_allTokens.push_back(t);
        // if (token == m_threeTokensSame && !oldTokens.empty()) {
        //     oldTokens.push_back(token);
        //     token = newTokens.back();
        //     newTokens.pop_back();
        // }
    }

    // for (const auto &token : oldTokens) {
    //     m_allTokens.push_back(token);
    // }

    SetupGame::shuffleTokens(m_allTokens);

    m_threeTokensSameChanged = true;
    m_threeTokensSame.clear();

    if (std::adjacent_find(m_currentTokens.begin(), m_currentTokens.end(), std::not_equal_to<>()) == m_currentTokens.end()) {
        clearAllTokens();
    }

}

void Game::clearAllTokens() {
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

    std::vector<std::string> oldTokens;
    for(int i = 0; i < 4 && !m_allTokens.empty(); ++i){
        std::string newToken = m_allTokens.back();
        m_allTokens.pop_back();
        oldTokens.push_back(m_currentTokens[i]);
        m_currentTokens[i] = newToken;
        m_currentHexagonTokens[i]->displayTokenImage(QString::fromStdString(newToken));
    }

    for (auto &t : oldTokens) {
        m_allTokens.push_back(t);
    }

    SetupGame::shuffleTokens(m_allTokens);
    checkDuplicateTokens();

    // std::vector<std::string> newTokens;

    // while (newTokens.size() < 4 && !m_allTokens.empty()) {
    //     newTokens.push_back(m_allTokens.back());
    //     m_allTokens.pop_back();
    // }

    // //mozda i ne treba u while newTokens.size() - proveriti ?
    // while (newTokens.size() == 4 && std::all_of(newTokens.begin(), newTokens.end(),
    //                                             [&] (const std::string& token) { return token == newTokens[0]; })) {
    //     // ako su svi isti vrati anzad
    //     m_allTokens.insert(m_allTokens.end(), newTokens.begin(), newTokens.end());
    //     // mesaj tokene iz setupgame???
    //     SetupGame::shuffleTokens(m_allTokens);
    //     // ponovo izvlaci
    //     newTokens.clear();
    //     for (int i = 0; i < 4 && !m_allTokens.empty(); ++i) {
    //         newTokens.push_back(m_allTokens.back());
    //         m_allTokens.pop_back();
    //     }
    // }

    // // postavi trenutne tokene
    // m_currentTokens = newTokens;
    // //vrati tokene u sve tokene za kasnije opet
    // m_allTokens.insert(m_allTokens.end(), newTokens.begin(), newTokens.end());
    // // mesaj tokene iz setupgame??
    // SetupGame::shuffleTokens(m_allTokens);

    // //display change!!!!!!!
    // if(m_threeTokensSameChanged == false) // ako ih je tri skoci gore
    //     checkDuplicateTokens();

}

void Game::removeSoloTilesAndTokens() {
/* 4
 * generate random number between 0 and 3
 * remove from currentTiles and currentTokens one Tile and one Token
 * processTurnEnd()
*/

    int randomIndex = rand() % 4;

    // if (!m_currentTiles.empty() && !m_currentTokens.empty()) {
    //     m_currentTiles.erase(m_currentTiles.begin() + randomIndex);
    //     m_currentTokens.erase(m_currentTokens.begin() + randomIndex);
    // }
    //qDebug() << randomIndex;
    //m_currentHexagons[randomIndex]->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);

    Tile newTile;
    if(!m_allTiles.empty()) {
        newTile = m_allTiles.back();
        m_allTiles.pop_back();
        //qDebug() << newTile.habitats();
        m_currentTiles[randomIndex]=newTile;
    }

    m_currentHexagons[randomIndex]->setTileData(newTile.tileNumber(), true, false, "", newTile.animals(), newTile.habitats(), newTile.rotation());


    std::string newToken;
    if(!m_allTokens.empty()){
        newToken=m_allTokens.back();
        m_allTokens.pop_back();
        m_currentTokens[randomIndex]=newToken;
    }

    m_currentHexagonTokens[randomIndex]->displayTokenImage(QString::fromStdString(newToken));

}

void Game::drawNewTile() {
// 5
// in currentTiles find the Tile that is missing and draw a new one

    // int emptyIndex =- 1;
    // for (int i = 0; i < 4; i++) {
    //     if(m_currentTiles[i].habitats().empty()) {
    //         qDebug() << "ok";
    //         emptyIndex=i;
    //     }
    // }

    Tile newTile;
    if(!m_allTiles.empty()) {
        newTile = m_allTiles.back();
        m_allTiles.pop_back();
        //qDebug() << newTile.habitats();
        m_currentTiles[m_currentSelectedTileIndex]=newTile;
    }

    m_currentHexagons[m_currentSelectedTileIndex]->setTileData(newTile.tileNumber(), true, false, "", newTile.animals(), newTile.habitats(), newTile.rotation());
}

void Game::drawNewToken(){
// 6
// in currentToken find the Token that is missing and draw a new one
    // int emptyIndex=-1;
    // for (int i=0; i<4; i++){
    //     if(m_currentTokens[i].empty()){
    //         emptyIndex=i;
    //         break;
    //     }
    // }

    std::string newToken;
    if(!m_allTokens.empty()){
        newToken=m_allTokens.back();
        m_allTokens.pop_back();
        m_currentTokens[m_currentSelectedTokenIndex]=newToken;
    }

    m_currentHexagonTokens[m_currentSelectedTokenIndex]->displayTokenImage(QString::fromStdString(newToken));
}

void Game::processTurnEnd() {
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
    //qDebug() << m_turnsLeft;
    m_currentPlayer->hexagonGrid()->setValidNeighbours(m_lastPlacedHexagon->getTileData()->getRow(), m_lastPlacedHexagon->getTileData()->getCol());
    m_lastPlacedHexagon = nullptr;
    if(m_playerOrder.last() == m_currentPlayer){
        m_currentPlayer = m_playerOrder[0];
        m_turnsLeft--;
        m_board->getTurnsLeftLabel()->setText("Turns left:  " + QString::number(m_turnsLeft));
        if(m_turnsLeft == 0){
            calculateScore();
            return;
            //display player names and points in new window
            //end game
        }
    }
    else{
        int index = m_playerOrder.indexOf(m_currentPlayer);
        m_currentPlayer = m_playerOrder[index+1];
    }
    //if placedTokenTile has only one habitat -> player pinecone number++
    drawNewTile();
    drawNewToken();
    if(m_singleplayer){
        removeSoloTilesAndTokens();
    }
    processTurnStart();
}

void Game::calculateScore(){
    for(auto& player : m_playerOrder){
        player->calculateScore();
    }
}
void Game::enableReplaceDuplicate() {
    //qDebug() << "Replace Duplicate enabled.";
}

void Game::onReplaceDuplicateButtonClicked() {
    //qDebug() << "Replace Duplicate button clicked.";
    if (m_threeTokensSame.empty()) {
        return;
    }

    std::vector<std::string> oldTokens;
    for(int i = 0; i < 3 && !m_allTokens.empty(); ++i){
        if(m_currentTokens[i] == m_threeTokensSame){
            std::string newToken = m_allTokens.back();
            //qDebug() << newToken;
            m_allTokens.pop_back();
            oldTokens.push_back(m_currentTokens[i]);
            m_currentTokens[i] = newToken;
            m_currentHexagonTokens[i]->displayTokenImage(QString::fromStdString(newToken));
        }
    }

    for (auto &t : oldTokens) {
        m_allTokens.push_back(t);
    }

    SetupGame::shuffleTokens(m_allTokens);

    m_threeTokensSameChanged = true;
    m_threeTokensSame.clear();

    if (std::adjacent_find(m_currentTokens.begin(), m_currentTokens.end(), std::not_equal_to<>()) == m_currentTokens.end()) {
        clearAllTokens();
    }

    m_board->disableReplaceDuplicateButton();
}

void Game::onUsePineconeButtonClicked() {
    qDebug() << "Use Pinecone button clicked.";
    //click Use Pinecone
            // * -> check current player pinecone number > 0
            //* -> display 2 new buttons (Clear All Tokens, Choose Any Tokens)
/*
    if(m_currentPlayer->pineconeNumber() >0){
        //m_board->enableOption1Button();
        m_board->enableOption2Button();
        //m_board->enableCancelOptionButton(); -OVO DUGME KAZE KIZA DA NI NE TREBA
    }else{
        //m_board->disableOption1Button();
        m_board->disableOption2Button();
        //m_board->enableCancelOptionButton(); -OVO DUGME KAZE KIZA DA NI NE TREBA
    }
*/
}

std::vector<std::string> Game::currentTokens() const {
    return m_currentTokens;
}

void Game::onCancelButtonClicked() {
    // qDebug() << "Cancel button clicked.";
    TileData* tileData = m_lastPlacedHexagon->getTileData();
    m_currentHexagons[m_currentSelectedTileIndex]->setTileData(tileData->getId(), true, false, "", tileData->getAnimals(), tileData->getHabitats(), tileData->getRotation());
    m_lastPlacedHexagon->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
    m_lastPlacedHexagon = nullptr;
    m_lastPlacedTile = nullptr;
    m_board->disableCancelButton();
    m_board->disableConfirmButton();
    m_board->disablegetRotateClockwiseButton();
    m_board->disableRotateCounterClockwiseButton();
}

void Game::onConfirmButtonClicked() {
    // qDebug() << "Confirm button clicked.";
    m_lastPlacedTile = nullptr;
    m_confirmButtonClicked = true;
    m_board->enableUndoButton();
    m_board->disableCancelButton();
    m_board->disableConfirmButton();
    m_board->disablegetRotateClockwiseButton();
    m_board->disableRotateCounterClockwiseButton();
    if(m_currentPlayerUsedPineconeChooseAny){
        for(int i = 0; i < m_board->getCurrentTokens().size(); i++){
            m_board->enableTokenButton(i);
        }
    }
    else{
        m_board->enableTokenButton(m_currentSelectedTileIndex);
    }
}

void Game::onRotateCounterClockwiseButtonClicked() {
    // qDebug() << "RotateCounterClockwise button clicked.";


    if (m_lastPlacedHexagon != nullptr && m_lastPlacedTile != nullptr) {
        TileData * info = m_lastPlacedHexagon->getTileData();
        int rot = info->getRotation();
        rot -= 60; // Rotacija u suprotnom smeru kazaljke na satu

        // da ne predje 360
        if (rot < 0) {
            rot += 360;
        }

        m_lastPlacedHexagon->setTileData(info->getId(),info->getPlacedTile(),info->getIsValid(),info->getPlacedToken(),info->getAnimals(),info->getHabitats(),rot); // Ažuriraj rotaciju pločice
        //m_lastPlacedHexagon->update();
        // qDebug() << "Nova rotacija trenutne pločice:" << rot;
    } else {
        // qDebug() << "Nema selektovane pločice za rotaciju.";
    }

}

void Game::onRotateClockwiseButtonClicked() {
    // qDebug() << "RotateClockwise button clicked.";

    if (m_lastPlacedHexagon != nullptr && m_lastPlacedTile != nullptr) {
        TileData * info = m_lastPlacedHexagon->getTileData();
        int rot = info->getRotation();
        rot += 60; // Rotacija u smeru kazaljke na satu

        // da ne predje 360
        if (rot >= 360) {
            rot -= 360;
        }
        //void setTileData(int id, bool placedTile, bool isValid, QString placedToken, QVector<QString> animals, QVector<QString> habitats, int rotation);
        m_lastPlacedHexagon->setTileData(info->getId(),info->getPlacedTile(),info->getIsValid(),info->getPlacedToken(),info->getAnimals(),info->getHabitats(),rot); // Ažuriraj rotaciju pločice
        //m_lastPlacedHexagon->update();
        // qDebug() << "Nova rotacija trenutne pločice:" << rot;
    } else {
        // qDebug() << "Nema selektovane pločice za rotaciju.";
    }

}

void Game::onLeftArrowButtonClicked() {
    qDebug() << "Left Arrow button clicked.";
}

void Game::onUndoButtonClicked() {
    // qDebug() << "Undo button clicked.";
    m_confirmButtonClicked = false;
    TileData* tileData = m_lastPlacedHexagon->getTileData();
    m_currentHexagons[m_currentSelectedTileIndex]->setTileData(tileData->getId(), true, false, "", tileData->getAnimals(), tileData->getHabitats(), tileData->getRotation());
    m_lastPlacedHexagon->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
    m_lastPlacedHexagon = nullptr;
    if(m_currentPlayerUsedPineconeChooseAny){
        for(int i = 0; i < m_board->getCurrentTokens().size(); i++){
            m_board->disableTokenButton(i);
        }
    }
    else{
        m_board->disableTokenButton(m_currentSelectedTileIndex);
    }
    m_board->disableUndoButton();
}

void Game::onRulesButtonClicked() {
    // qDebug() << "Rules button clicked.";
    QUrl url("https://drive.google.com/file/d/1fY8-__M2f0QSxvBi0P2oycG6F0l1yJiI/view");

    if (!QDesktopServices::openUrl(url)) {
        qDebug() << "Failed to open PDF.";
    }
}

void Game::onRightArrowButtonClicked() {
    qDebug() << "Right Arrow button clicked.";
}

void Game::onHexagonClicked(Hexagon* hexagon) {
    TileData* tileData = hexagon->getTileData();
    // // qDebug() << "Hexagon clicked at row:" << tileData->getRow()
    //          << "col:" << tileData->getCol()
    //          << tileData->getPlacedTile();
    if(m_currentSelectedTile != nullptr && !tileData->getPlacedTile() && tileData->getIsValid()){
        hexagon->setTileData(m_currentSelectedTile->getId(), true, false, "", m_currentSelectedTile->getAnimals(), m_currentSelectedTile->getHabitats(), m_currentSelectedTile->getRotation());
        m_lastPlacedTile = hexagon->getTileData();
        m_currentSelectedTile = nullptr;
        m_currentHexagons[m_currentSelectedTileIndex]->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
        m_lastPlacedHexagon = hexagon;
        m_board->enableCancelButton();
        m_board->enableConfirmButton();
        m_board->enablegetRotateClockwiseButton();
        m_board->enableRotateCounterClockwiseButton();
    }
    else if(m_lastPlacedTile != nullptr && m_currentSelectedToken == "" && !tileData->getPlacedTile() && tileData->getIsValid()){
        // qDebug() << m_lastPlacedTile->getId() << m_lastPlacedTile->getHabitats();
        hexagon->setTileData(m_lastPlacedTile->getId(), true, false, "", m_lastPlacedTile->getAnimals(), m_lastPlacedTile->getHabitats(), m_lastPlacedTile->getRotation());
        m_lastPlacedHexagon->setTileData(0, false, true, "", QVector<QString>(), QVector<QString>(), 0);
        m_lastPlacedHexagon = hexagon;
        m_lastPlacedTile = m_lastPlacedHexagon->getTileData();
    }
    else if(m_currentSelectedToken != ""
               && tileData->getPlacedTile()
               && tileData->getPlacedToken() == ""
               && tileData->getAnimals().contains(m_currentSelectedToken)){
        hexagon->setTileData(tileData->getId(), true, false, m_currentSelectedToken, tileData->getAnimals(), tileData->getHabitats(), tileData->getRotation());
        m_placedTokenTile = hexagon;
        m_board->disableUndoButton();
        m_board->disableTokenButton(m_currentSelectedTokenIndex);
        m_lastPlacedTile = nullptr;
        m_currentSelectedToken = nullptr;
        processTurnEnd();
    }
}

void Game::onCurrentHexagonClicked(Hexagon* hexagon) {
    // qDebug() << "Current hexagon clicked at row:" << hexagon->getTileData()->getRow()
    // << "col:" << hexagon->getTileData()->getCol()
    // << hexagon->getTileData()->getId();
    if(m_lastPlacedHexagon == nullptr && !m_confirmButtonClicked){
        m_currentSelectedTile = hexagon->getTileData();
        for(int i = 0; i < m_currentTiles.size(); i++){
            if(m_currentTiles[i].tileNumber() == m_currentSelectedTile->getId()){
                m_currentSelectedTileIndex = i;
                qDebug() << i;
            }
        }
    }
}

void Game::onCurrentTokenClicked(Token* token){
    // qDebug() << "Current token clicked:" << token->getIndex();
    m_currentSelectedToken = QString::fromStdString(m_currentTokens[token->getIndex()]);
    m_currentSelectedTokenIndex = token->getIndex();
}

//void Game::onOption2ButtonClicked(){
    /*
    click Use Pinecone - OVA PROVERA JE URAADJENA U MEETODI on onUsePineconeButtonClicked
    * -> check current player pinecone number > 0
    * -> display 2 new buttons (Clear All Tokens, Choose Any Tokens)
    *
    * click Clear All Tokens
    -> if currentPlayerUsedPineconeClearAllTokens == false
    -> clearAllTokens()
    -> currentPlayerUsedPineconeClearAllTokens = true
    -> current player pinecone number - 1
    -> display change
     */

    //int m_pineconeNumber;
    //bool m_pineconeButtonActivated;
    //bool m_currentPlayerUsedPineconeChooseAny;
    //bool m_currentPlayerUsedPineconeClearAllTokens;

    //qDebug()<<"click Clear All Tokens - option2 game metod";

    //if(m_currentPlayerUsedPineconeClearAllTokens == false){
        //bool trenutno_Aktiviran = !(m_currentPlayer->pineconeButtonActivated());
        //int broj_pin = m_currentPlayer->pineconeNumber();
        //clearAllTokens();
        //m_currentPlayerUsedPineconeClearAllTokens = true;
        //broj_pin --;
        //m_currentPlayer->setPineconeNumber(broj_pin);
        //m_currentPlayer->setPineconeButtonActivated(!trenutno_Aktiviran);
   // }

//}


void Game::onFreeChoiceButtonClicked() {
    if ((m_currentPlayer->pineconeNumber() > 0 ) && (m_currentPlayerUsedPineconeChooseAny == false)) {
        m_currentPlayerUsedPineconeChooseAny = true;
        m_currentPlayer->setPineconeNumber(m_currentPlayer->pineconeNumber() - 1);
        qDebug() << "Free choice activated. Pinecones left: " << m_currentPlayer->pineconeNumber();
    } else {
        qDebug() << "Free choice not allowed.";
    }
}

void Game::onReplaceTokensButtonClicked(){
    if ((m_currentPlayer->pineconeNumber() > 0) && (m_currentPlayerUsedPineconeClearAllTokens == false)) {
        m_currentPlayerUsedPineconeClearAllTokens = true;
        clearAllTokens();
        m_currentPlayer->setPineconeNumber(m_currentPlayer->pineconeNumber() - 1);
        qDebug() << "Replace Tokens activated. Pinecones left: " << m_currentPlayer->pineconeNumber();
    } else {
        qDebug() << "Replace Tokens not allowed.";
    }
}


QVector<Player*> Game::playerOrder() const
{
    return m_playerOrder;
}

Board *Game::board() const {
    return m_board;
}

std::vector<Tile> Game::currentTiles() const {
    return m_currentTiles;
}



