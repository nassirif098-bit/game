#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <random>
#include "Obstacle.hpp"
#include "Coin.hpp"

// ============================================================
//  Reward — reward given to player at level completion
// ============================================================
struct Reward {
    std::string name;        // Name of the reward
    std::string description; // Description shown to player
    int         bonusScore;  // Bonus points awarded
    int         bonusLives;  // Bonus lives (0 if no life)
};

// ============================================================
//  LevelConfig — level configuration data
// ============================================================
struct LevelConfig {
    int         levelNumber   = 1;
    float       scrollSpeed   = 200.f;  // Background scroll speed
    int         targetCoins   = 20;     // How many coins needed to complete level
    std::string bgTexturePath = "";     // Level background path
    Reward      completionReward;       // End-of-level reward
};

// ============================================================
//  Level — manages complete level state (infinite coins)
// ============================================================
class Level {
public:
    Level() = default;

    // Initialize level with configuration and coin texture
    void loadWithoutEnemies(const LevelConfig& config, const sf::Texture& coinTex);

    // Update level logic - spawns new coins automatically
    void updateNoEnemies(float dt, float scrollSpeed);

    // Draw all level elements
    void draw(sf::RenderWindow& window);

    // Reset level
    void reset(const sf::Texture& coinTex);

    void incrementCollectedCoins() { coinsCollected++; }
    // --- Getters ---
    std::vector<Coin>& getCoins() { return coins; }
    const std::vector<Coin>& getCoins() const { return coins; }

    bool   isComplete()        const; // Target coins collected
    int    getCoinsLeft()      const;
    int    getCoinsCollected() const;
    int    getTargetCoins()    const;
    const Reward& getReward()  const { return config.completionReward; }
    int    getLevelNumber()    const { return config.levelNumber; }
    float  getScrollSpeed()    const { return config.scrollSpeed; }

private:
    LevelConfig         config;
    std::vector<Coin>   coins;
    const sf::Texture*  coinTexture = nullptr;
    int                 coinsCollected = 0;
    
    // Random generation for infinite coins
    std::mt19937 rng{std::random_device{}()};
    float spawnTimer = 0.f;
    float spawnDelay = 0.5f; // Spawn a coin every 0.5 seconds
    
    // Spawn a single coin at a random position on the right side
    void spawnCoin();
};

// ============================================================
//  LevelFactory — creates configurations for each level
// ============================================================
namespace LevelFactory {
    LevelConfig makeLevel1();
    LevelConfig makeLevel2();
    LevelConfig makeLevel3();
    LevelConfig getLevel(int n);
}