#include "game.h"
#include "setupGame.h"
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


    bool m_threeTokensSameChanged = true;
    std::vector<std::string> newTokens;

    while (newTokens.size() < 4 && !m_allTokens.empty()) {
        newTokens.push_back(m_allTokens.back());
        m_allTokens.pop_back();
    }


    //mozda i ne treba u while newTokens.size() - proveriti ?
    while (newTokens.size() == 4 && std::all_of(newTokens.begin(), newTokens.end(),
                                                [&] (const std::string& token) { return token == newTokens[0]; })) {
        // ako su svi isti vrati anzad
        m_allTokens.insert(m_allTokens.end(), newTokens.begin(), newTokens.end());
        //shuffleTokens(m_allTokens);  // mesaj tokene iz setupgame???

        // ponovo izvlaci
        newTokens.clear();
        for (int i = 0; i < 4 && !m_allTokens.empty(); ++i) {
            newTokens.push_back(m_allTokens.back());
            m_allTokens.pop_back();
        }
    }

    //  Ako nisu svi 4 tokena ista, proveri da li su 3 ista?
    const std::string& firstToken=newTokens[0];
    int num = 0;

    for(const auto& token : newTokens){
            if(token == firstToken){
                num++;
        }
    }

    if(num == 3){ //ako ima tri menjaj na false
        m_threeTokensSameChanged = false;
    }

    // postavi trenutne tokene
    m_currentTokens = newTokens;
    //vrati tokene u sve tokene za kasnije opet
    m_allTokens.insert(m_allTokens.end(), newTokens.begin(), newTokens.end());
    //shuffleTokens(m_allTokens);  // mesaj tokene iz setupgame??

    if(m_threeTokensSameChanged == false) // ako ih je tri skoci gore
        checkDuplicateTokens();

}

void Game::removeSoloTilesAndTokens(){
/* 4
 * generate random number between 0 and 3
 * remove from currentTiles and currentTokens one Tile and one Token
 * processTurnEnd()
*/

    // 1. Generate random number between 0 and 3
    int randomIndex = rand() % 4;  // Generišemo slučajni broj između 0 i 3

    // 2. Remove one Tile and one Token
    if (!m_currentTiles.empty() && !m_currentTokens.empty()) {
        m_currentTiles.erase(m_currentTiles.begin() + randomIndex);  // Uklanjamo jedan Tile
        m_currentTokens.erase(m_currentTokens.begin() + randomIndex);  // Uklanjamo jedan Token
    }

    // 3. Process turn end
    processTurnEnd();  // Pozivamo funkciju koja završava potez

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


