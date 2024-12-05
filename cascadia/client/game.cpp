#include "game.h"

Game::Game(std::vector<Tile> &currentTiles,
           std::vector<Tile> &allTiles,
           std::vector<std::string> &currentTokens,
           std::vector<std::string> &allTokens)
    : m_currentTiles(currentTiles), m_allTiles(allTiles), m_currentTokens(currentTokens), m_allTokens(allTokens)
{
    int m_turnsLeft = 19;
}

void Game::processTurnStart(){
        m_threeTokensSameChanged = false;
        checkDuplicateTokens();
}

void Game::checkDuplicateTokens(){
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
    for(const auto& token : m_currentTokens){
        tokenCount[token]++;
    }

    std::string maxKey;
    int maxCount=0;
    for(const auto& [key, count] : tokenCount){
        if(count>maxCount){
            maxCount=count;
            maxKey=key;
        }
    }
    if(maxCount==4){
        clearAllTokens();
    }else if(maxCount==3 && !m_threeTokensSameChanged){
        m_threeTokensSame=maxKey;
        enableReplaceDuplicate();
    }

}

void Game::clearDuplicateTokens(){
/* 2
 * draw 3 new tokens from allTokens
 * replace currentToken == threeTokensSame with new token
 * return 3 old tokens to allTokens
 * shuffle allTokens
 * threeTokensSameChanged = true
 * threeTokensSame = ""
 * if currentTokens are same -> clearAllTokens()
*/
}

void Game::clearAllTokens(){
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
}

void Game::removeSoloTilesAndTokens(){
/* 4
 * generate random number between 0 and 3
 * remove from currentTiles and currentTokens one Tile and one Token
 * processTurnEnd()
*/
}

void Game::drawNewTile(){
// 5
// in currentTiles find the Tile that is missing and draw a new one
}

void Game::drawNewToken(){
// 6
// in currentToken find the Token that is missing and draw a new one
}

void Game::processTurnEnd(){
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
}
void Game::enableReplaceDuplicate() {
}


