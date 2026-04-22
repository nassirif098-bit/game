#include "Level.hpp"
#include <algorithm>
#include <random>

void Level::load(const LevelConfig& cfg, sf::Texture& enemyTex, const sf::Texture& coinTex) {
    config         = cfg;
    coinTexture    = &coinTex;
    coinsCollected = 0;
    buildPlatforms();
    buildEnemies(enemyTex);
    spawnCoins(coinTex);
}

void Level::buildPlatforms() {
    obstacles.clear();
    // Sol invisible de base uniquement — le joueur reste au sol
    obstacles.emplace_back(0.f, 520.f, 800.f, 40.f, false);
}

void Level::buildEnemies(sf::Texture& enemyTex) {
    enemies.clear();
    if (config.levelNumber == 1)
        enemies.emplace_back(enemyTex, sf::Vector2f{600.f, 475.f});
    else if (config.levelNumber == 2) {
        enemies.emplace_back(enemyTex, sf::Vector2f{450.f, 475.f});
        enemies.emplace_back(enemyTex, sf::Vector2f{680.f, 475.f});
    } else {
        enemies.emplace_back(enemyTex, sf::Vector2f{350.f, 475.f});
        enemies.emplace_back(enemyTex, sf::Vector2f{560.f, 475.f});
        enemies.emplace_back(enemyTex, sf::Vector2f{720.f, 475.f});
    }
}

void Level::spawnCoins(const sf::Texture& coinTex) {
    coins.clear();
    coinTexture = &coinTex;
    coinsCollected = 0;

    std::vector<sf::Vector2f> positions;
    
    int count = config.coinCount;
    
    // Positions des plateformes aériennes (entre Y = 200 et Y = 380)
    // Les pièces seront placées sur ou près de ces plateformes
    
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distX(120.f, 680.f);
    std::uniform_real_distribution<float> distY(220.f, 360.f);  // Entre les plateformes
    std::uniform_int_distribution<int> distFormation(0, 2);      // Type de formation
    
    for (int i = 0; i < count; ++i) {
        float xPos = distX(rng);
        float yPos;
        
        int formation = distFormation(rng);
        
        switch(formation) {
            case 0: // Pièce seule
                yPos = distY(rng);
                positions.push_back({xPos, yPos});
                break;
                
            case 1: // Groupe horizontal (2-3 pièces à la même hauteur)
                {
                    int groupSize = 2 + (rand() % 2);
                    float startX = xPos;
                    float yGroup = distY(rng);
                    for (int j = 0; j < groupSize && i < count; ++j) {
                        positions.push_back({startX + j * 35.f, yGroup});
                        i++;
                    }
                    i--; // Ajuster l'index
                }
                break;
                
            case 2: // Escalier (pièces en diagonale)
                {
                    int stairSize = 3;
                    float startY = distY(rng);
                    for (int j = 0; j < stairSize && i < count; ++j) {
                        positions.push_back({xPos + j * 30.f, startY - j * 15.f});
                        i++;
                    }
                    i--;
                }
                break;
        }
    }
    
    // Ajouter des pièces spécifiques près des plateformes spéciales
    if (config.levelNumber >= 2) {
        // Pièces près de la plateforme dangereuse
        positions.push_back({360.f, 310.f});
        positions.push_back({370.f, 310.f});
        
        // Pièces près de l'autre plateforme
        positions.push_back({560.f, 260.f});
    }
    
    if (config.levelNumber >= 3) {
        // Pièces en hauteur (défi)
        positions.push_back({220.f, 210.f});
        positions.push_back({250.f, 210.f});
        positions.push_back({280.f, 210.f});
        
        positions.push_back({660.f, 290.f});
        positions.push_back({690.f, 290.f});
    }

    for (const auto& p : positions)
        coins.emplace_back(coinTex, p);
}

void Level::update(float dt, sf::Vector2f playerPos) {
    for (auto& e : enemies) e.update(dt, playerPos);
    for (auto& c : coins)   c.update(dt, 0.f);

    coinsCollected = 0;
    for (const auto& c : coins)
        if (c.isCollected()) coinsCollected++;
}

void Level::draw(sf::RenderWindow& window) {
    for (auto& o : obstacles) o.draw(window);
    for (auto& c : coins)     c.draw(window);
    for (auto& e : enemies)   e.draw(window);
}

void Level::reset(const sf::Texture& coinTex) {
    coinsCollected = 0;
    for (auto& e : enemies) e.reset();
    if (coinTexture) spawnCoins(*coinTexture);
}

bool Level::isComplete() const {
    int collected = 0;
    for (const auto& c : coins)
        if (c.isCollected()) collected++;
    return collected >= config.coinCount;
}

int Level::getCoinsLeft() const {
    int collected = 0;
    for (const auto& c : coins)
        if (c.isCollected()) collected++;
    return config.coinCount - collected;
}

int Level::getCoinsCollected() const {
    int collected = 0;
    for (const auto& c : coins)
        if (c.isCollected()) collected++;
    return collected;
}

namespace LevelFactory {

LevelConfig makeLevel1() {
    LevelConfig c;
    c.levelNumber = 1;
    c.coinCount   = 10;
    c.completionReward = {"Vie Supplementaire", "+1 vie !", 150, 1};
    return c;
}

LevelConfig makeLevel2() {
    LevelConfig c;
    c.levelNumber = 2;
    c.coinCount   = 12;
    c.completionReward = {"Boost de Score", "Bonus 300 points !", 300, 0};
    return c;
}

LevelConfig makeLevel3() {
    LevelConfig c;
    c.levelNumber = 3;
    c.coinCount   = 15;
    c.completionReward = {"Champion !", "Jeu termine !", 500, 0};
    return c;
}

LevelConfig getLevel(int n) {
    switch (n) {
        case 1:  return makeLevel1();
        case 2:  return makeLevel2();
        case 3:  return makeLevel3();
        default: return makeLevel3();
    }
}

} // namespace LevelFactory