#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <algorithm>
#include <sstream>
#include <cstdlib>
#include <ctime>
#include <random>

#include "entities/Player.hpp"
#include "entities/Bullet.hpp"
#include "entities/Obstacle.hpp"
#include "entities/ObstacleRunner.hpp"
#include "entities/Coin.hpp"
#include "entities/Level.hpp"
#include "entities/GameOverScreen.hpp"
#include "utils/SoundManager.hpp"
#include "utils/Math.hpp"
#include "entities/PlatformTile.hpp"

// ============================================================
//  Game states
// ============================================================
enum class GameState {
    Menu,
    About,
    Playing,
    LevelComplete,
    GameOver
};

int main() {

    // ============================================================
    // 1. CREATE WINDOW
    // ============================================================
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My Game",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(60);

    // ============================================================
    // 2. SOUND SYSTEM
    // ============================================================
    SoundManager sounds;
    if (!sounds.loadAll()) return -1;
    sounds.playMenuMusic();

    // ============================================================
    // 3. LOAD ASSETS
    // ============================================================
    sf::Font font;
    if (!font.openFromFile("Assets/font.ttf")) {
        std::cerr << "Failed to load font\n"; return -1;    
    }

    // Player textures
    sf::Texture run1Texture, run2Texture;
    if (!run1Texture.loadFromFile("Assets/run1.png")) { std::cerr << "Failed run1\n"; return -1; }
    if (!run2Texture.loadFromFile("Assets/run2.png")) { std::cerr << "Failed run2\n"; return -1; }

    // Game background - infinite scroll
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("Assets/Background.png")) { std::cerr << "Failed background\n"; return -1; }
    sf::Sprite gameBg1(bgTexture), gameBg2(bgTexture);
    gameBg1.setScale({800.f / bgTexture.getSize().x, 600.f / bgTexture.getSize().y});
    gameBg2.setScale({800.f / bgTexture.getSize().x, 600.f / bgTexture.getSize().y});
    gameBg1.setPosition({0.f, 0.f});
    gameBg2.setPosition({800.f, 0.f});
    float gameBgScrollX     = 0.f;
    float gameBgScrollSpeed = 200.f;

    // Menu background - infinite scroll
    sf::Texture menuBgTexture;
    if (!menuBgTexture.loadFromFile("Assets/menu_bg.png")) { std::cerr << "Failed menu_bg\n"; return -1; }
    sf::Sprite menuBg1(menuBgTexture), menuBg2(menuBgTexture);
    menuBg1.setScale({800.f / menuBgTexture.getSize().x, 600.f / menuBgTexture.getSize().y});
    menuBg2.setScale({800.f / menuBgTexture.getSize().x, 600.f / menuBgTexture.getSize().y});
    menuBg1.setPosition({0.f, 0.f});
    menuBg2.setPosition({800.f, 0.f});
    float bgScrollX     = 0.f;
    float bgScrollSpeed = 40.f;

    // Obstacle runner texture
    sf::Texture sol2Texture;
    if (!sol2Texture.loadFromFile("Assets/sol2.png")) { std::cerr << "Failed sol2\n"; return -1; }

    // Heart texture for HUD
    sf::Texture heartTexture;
    if (!heartTexture.loadFromFile("Assets/heart_pixel.png")) { std::cerr << "Failed heart\n"; return -1; }

    // Coin texture
    sf::Texture coinTexture;
    if (!coinTexture.loadFromFile("Assets/coin.png")) { 
        std::cerr << "ERROR: Coin texture not loaded! Make sure coin.png exists in Assets folder!" << std::endl;
        return -1;
    }
    std::cout << "Coin texture loaded successfully!" << std::endl;

    // ============================================================
    // 4. MENU BUTTONS
    // ============================================================
    sf::RectangleShape boxPlay({220.f, 60.f});
    boxPlay.setPosition({290.f, 240.f});
    boxPlay.setFillColor(sf::Color(0, 170, 255, 130));
    boxPlay.setOutlineThickness(2.f);
    boxPlay.setOutlineColor(sf::Color(0, 170, 255, 180));

    sf::RectangleShape boxAbout({220.f, 60.f});
    boxAbout.setPosition({290.f, 330.f});
    boxAbout.setFillColor(sf::Color(0, 170, 255, 130));
    boxAbout.setOutlineThickness(2.f);
    boxAbout.setOutlineColor(sf::Color(0, 170, 255, 180));

    sf::RectangleShape boxQuit({220.f, 60.f});
    boxQuit.setPosition({290.f, 420.f});
    boxQuit.setFillColor(sf::Color(0, 170, 255, 130));
    boxQuit.setOutlineThickness(2.f);
    boxQuit.setOutlineColor(sf::Color(0, 170, 255, 180));

    sf::Text titleText(font, "My Game", 58);
    titleText.setFillColor(sf::Color(176, 255, 255));
    titleText.setOutlineColor(sf::Color(0, 255, 255));
    titleText.setOutlineThickness(2.f);
    titleText.setPosition({270.f, 82.f});

    sf::Text btnPlay(font,  "Play",  36);
    sf::Text btnAbout(font, "About", 36);
    sf::Text btnQuit(font,  "Quit",  36);
    btnPlay.setFillColor(sf::Color(176, 255, 255));   btnPlay.setOutlineColor(sf::Color(10,30,80));  btnPlay.setOutlineThickness(1.f);  btnPlay.setPosition({360.f,252.f});
    btnAbout.setFillColor(sf::Color(176, 255, 255));  btnAbout.setOutlineColor(sf::Color(10,30,80)); btnAbout.setOutlineThickness(1.f); btnAbout.setPosition({350.f,342.f});
    btnQuit.setFillColor(sf::Color(176, 255, 255));   btnQuit.setOutlineColor(sf::Color(10,30,80));  btnQuit.setOutlineThickness(1.f);  btnQuit.setPosition({360.f,432.f});

    // ============================================================
    // 5. ABOUT PAGE
    // ============================================================
    sf::Text aboutTitle(font, "About", 48);
    aboutTitle.setFillColor(sf::Color(220, 180, 255));
    aboutTitle.setOutlineColor(sf::Color::Black);
    aboutTitle.setOutlineThickness(2.f);
    aboutTitle.setPosition({330.f, 40.f});

    sf::RectangleShape boxAboutBg({640.f, 400.f});
    boxAboutBg.setPosition({80.f, 110.f});
    boxAboutBg.setFillColor(sf::Color(10, 10, 30, 210));
    boxAboutBg.setOutlineThickness(2.f);
    boxAboutBg.setOutlineColor(sf::Color(100, 100, 200));

    sf::Text aboutText(font,
        "--- MISSION ---\n"
        "Collecte toutes les pieces pour passer au niveau suivant!\n\n"
        "> CONTROLES\n"
        "  [Right]  Avancer\n"
        "  [Left]   Reculer\n"
        "  [Up/Space] Sauter (double saut)\n"
        "  [Z]      Tirer\n\n"
        "--- REGLES ---\n"
        "Evite les obstacles!\n"
        "3 vies — collecte toutes les pieces pour gagner.",
        20);
    aboutText.setFillColor(sf::Color(200, 200, 255));
    aboutText.setPosition({100.f, 125.f});

    sf::RectangleShape boxBack({160.f, 45.f});
    boxBack.setPosition({25.f, 528.f});
    boxBack.setFillColor(sf::Color(10, 10, 30, 210));
    boxBack.setOutlineThickness(2.f);
    boxBack.setOutlineColor(sf::Color(100, 100, 200));

    sf::Text btnBack(font, "<- Back", 28);
    btnBack.setFillColor(sf::Color(255, 180, 180));
    btnBack.setPosition({32.f, 534.f});

    // ============================================================
    // 6. HUD (Heads Up Display)
    // ============================================================
    sf::RectangleShape timerBox({180.f, 45.f});
    timerBox.setPosition({310.f, 15.f});
    timerBox.setFillColor(sf::Color(20, 25, 45, 230));
    timerBox.setOutlineThickness(3.f);
    timerBox.setOutlineColor(sf::Color(0, 180, 255));

    sf::Text labelTime(font, "REMAINING", 14);
    labelTime.setPosition({310.f, 0.f});
    labelTime.setFillColor(sf::Color(0, 180, 255));

    sf::Text timerText(font, "", 32);
    timerText.setFillColor(sf::Color::White);
    timerText.setOutlineColor(sf::Color::Black);
    timerText.setOutlineThickness(2.f);
    timerText.setPosition({335.f, 18.f});

    sf::RectangleShape timerBarBG({200.f, 15.f});
    timerBarBG.setPosition({300.f, 65.f});
    timerBarBG.setFillColor(sf::Color(50, 50, 50, 150));
    timerBarBG.setOutlineThickness(2.f);
    timerBarBG.setOutlineColor(sf::Color::White);

    sf::RectangleShape timerBarFill({200.f, 15.f});
    timerBarFill.setPosition({300.f, 65.f});
    timerBarFill.setFillColor(sf::Color(0, 150, 255));

    // Hearts display
    std::vector<sf::Sprite> hearts;
    for (int i = 0; i < 3; i++) {
        sf::Sprite heart(heartTexture);
        heart.setScale({0.5f, 0.5f});
        heart.setPosition({15.f + i * 40.f, 15.f});
        hearts.push_back(heart);
    }

    sf::Text scoreText(font, "Score: 0", 20);
    scoreText.setFillColor(sf::Color(255, 215, 60));
    scoreText.setOutlineColor(sf::Color::Black);
    scoreText.setOutlineThickness(1.5f);
    scoreText.setPosition({10.f, 560.f});

    sf::Text coinsText(font, "Pieces: 0/0", 20);
    coinsText.setFillColor(sf::Color(255, 200, 50));
    coinsText.setOutlineColor(sf::Color::Black);
    coinsText.setOutlineThickness(1.5f);
    coinsText.setPosition({600.f, 560.f});

    sf::Text levelText(font, "Niveau 1", 20);
    levelText.setFillColor(sf::Color(120, 190, 255));
    levelText.setOutlineColor(sf::Color::Black);
    levelText.setOutlineThickness(1.5f);
    levelText.setPosition({680.f, 10.f});

    // ============================================================
    // 7. GAME OVER SCREEN
    // ============================================================
    GameOverScreen gameOverScreen;
    gameOverScreen.loadFont("Assets/font.ttf");

    // ============================================================
    // 8. GAME ENTITIES
    // ============================================================
    Player player(run1Texture, run2Texture, sounds);

    // Bullet system
    static constexpr int BULLET_POOL = 8;
    std::vector<Bullet> bullets(BULLET_POOL);
    float shootCooldown = 0.f;

    PlatformManager platformManager;

    // ============================================================
    // 9. SCORE VARIABLES
    // ============================================================
    int totalCoinsCollected = 0;
    int totalScore = 0;

    // ============================================================
    // 10. LEVEL SYSTEM
    // ============================================================
    int   currentLevelNum = 1;
    Level currentLevel;
    
    // Function to start a level
    auto startLevel = [&](int n) {
        currentLevelNum = n;
        totalCoinsCollected = 0;
        platformManager.generateLevel(n);
        currentLevel.load(LevelFactory::getLevel(n), coinTexture);
        std::cout << "Level " << n << " started" << std::endl;
    };

    // ============================================================
    // 11. OBSTACLE RUNNERS (moving obstacles)
    // ============================================================
    std::vector<ObstacleRunner> runners;
    std::mt19937 rng(std::random_device{}());
    std::uniform_real_distribution<float> distDelay(1.5f, 3.5f);
    float spawnTimer = 0.f;
    float spawnDelay = 2.f;
    float groundY    = 460.f;

    // ============================================================
    // 12. GAME VARIABLES
    // ============================================================
    GameState gameState = GameState::Menu;
    float pulseTimer    = 0.f;
    float gameTimer     = 60.f;

    sf::Clock clock;

    // Initial platform generation
    platformManager.generateLevel(currentLevelNum);

    // ============================================================
    // 13. MAIN GAME LOOP
    // ============================================================
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f) dt = 0.05f;
        pulseTimer += dt;

        // --------------------------------------------------------
        // HANDLE EVENTS
        // --------------------------------------------------------
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Mouse click handling
            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mouse = {(float)click->position.x, (float)click->position.y};

                if (gameState == GameState::Menu) {
                    if (boxPlay.getGlobalBounds().contains(mouse)) {
                        player.reset();
                        for (auto& b : bullets) b.deactivate();
                        runners.clear();
                        spawnTimer = 0.f;
                        gameTimer  = 60.f;
                        sounds.stopMenuMusic();
                        startLevel(1);
                        gameState = GameState::Playing;
                    }
                    if (boxAbout.getGlobalBounds().contains(mouse))
                        gameState = GameState::About;
                    if (boxQuit.getGlobalBounds().contains(mouse))
                        window.close();
                }

                if (gameState == GameState::About) {
                    if (boxBack.getGlobalBounds().contains(mouse))
                        gameState = GameState::Menu;
                }
            }

            // Game over screen event handling
            if (gameState == GameState::GameOver) {
                gameOverScreen.handleEvent(*event, window);

                if (gameOverScreen.wantsNext()) {
                    startLevel(currentLevelNum + 1);
                    player.reset();
                    runners.clear();
                    spawnTimer = 0.f;
                    gameTimer  = 60.f;
                    gameState  = GameState::Playing;
                }
                else if (gameOverScreen.wantsRestart()) {
                    currentLevel.reset(coinTexture);
                    player.reset();
                    runners.clear();
                    spawnTimer = 0.f;
                    gameTimer  = 60.f;
                    gameState  = GameState::Playing;
                }
                else if (gameOverScreen.wantsMenu()) {
                    player.reset();
                    runners.clear();
                    gameTimer = 60.f;
                    sounds.playMenuMusic();
                    gameState = GameState::Menu;
                }
            }

            // Escape key returns to menu
            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape && gameState == GameState::Playing) {
                    sounds.playMenuMusic();
                    gameState = GameState::Menu;
                }
            }
        }

        // --------------------------------------------------------
        // UPDATE LOGIC
        // --------------------------------------------------------

        // Menu/About background scrolling
        if (gameState == GameState::Menu || gameState == GameState::About) {
            bgScrollX -= bgScrollSpeed * dt;
            if (bgScrollX <= -800.f) bgScrollX = 0.f;
            menuBg1.setPosition({bgScrollX, 0.f});
            menuBg2.setPosition({bgScrollX + 800.f, 0.f});
            if (!sounds.isMenuPlaying()) sounds.playMenuMusic();
        }

        // Menu button pulse animation
        if (gameState == GameState::Menu) {
            boxPlay.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f));
            boxAbout.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f + 1.f));
            boxQuit.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f + 2.f));
        }

        // GAMEPLAY UPDATE
        if (gameState == GameState::Playing) {

            // Update platforms
            platformManager.update(dt, gameBgScrollSpeed);

            // Update player with platform collision
            const auto& platformsForPlayer = platformManager.getPlatforms();
            player.handleInput(dt, platformsForPlayer);

            // Check if player is dead
            if (player.getState() == PlayerState::Dead) {
                sounds.playMenuMusic();
                gameOverScreen.setup(GameOverMode::Defeat,
                    player.getScore(), currentLevelNum,
                    currentLevel.getCoinsCollected());
                gameState = GameState::GameOver;
            }

            // Timer update
            gameTimer -= dt;
            if (gameTimer < 0.f) gameTimer = 0.f;

            // Timer bar visual effects
            float timerRatio = gameTimer / 60.f;
            timerBarFill.setSize({200.f * timerRatio, 15.f});

            if (gameTimer <= 10.f) {
                timerBarFill.setFillColor(sf::Color(255, 50, 50));
                if (std::sin(pulseTimer * 10.f) > 0)
                    timerBarFill.setFillColor(sf::Color(255, 150, 150));
                float flash = std::abs(std::sin(pulseTimer * 10.f));
                timerText.setFillColor(flash > 0.5f ? sf::Color::Red : sf::Color::White);
                float shake = (float)(std::rand() % 5) - 2.f;
                timerText.setPosition({335.f + shake, 18.f + shake});
                timerBox.setOutlineColor(sf::Color::Red);
            } else {
                timerBarFill.setFillColor(sf::Color(0, 150, 255));
                timerText.setFillColor(sf::Color::White);
                timerText.setPosition({335.f, 18.f});
                timerBox.setOutlineColor(sf::Color(0, 180, 255));
            }

            // Time's up - game over
            if (gameTimer <= 0.f) {
                sounds.playMenuMusic();
                gameOverScreen.setup(GameOverMode::Defeat,
                    player.getScore(), currentLevelNum,
                    currentLevel.getCoinsCollected());
                gameState = GameState::GameOver;
            }

            // Update timer display
            std::ostringstream ss;
            int secs = (int)gameTimer;
            ss << "TIME  " << (secs < 10 ? "0" : "") << secs;
            timerText.setString(ss.str());

            // Update hearts display based on player lives
            for (int i = 0; i < 3; i++)
                hearts[i].setColor(i < player.getLives()
                    ? sf::Color::White
                    : sf::Color(50, 50, 50, 150));

            // Scrolling background
            gameBgScrollX -= gameBgScrollSpeed * dt;
            if (gameBgScrollX <= -800.f) gameBgScrollX = 0.f;
            gameBg1.setPosition({gameBgScrollX, 0.f});
            gameBg2.setPosition({gameBgScrollX + 800.f, 0.f});

            // Shooting mechanic
            shootCooldown -= dt;
            if (shootCooldown <= 0.f &&
                sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Z))
            {
                for (auto& b : bullets) {
                    if (!b.isActive()) {
                        sf::Vector2f from = player.getPosition();
                        from.x += 30.f; from.y += 15.f;
                        b.shoot(from, {1.f, 0.f});
                        shootCooldown = 0.35f;
                        break;
                    }
                }
            }
            for (auto& b : bullets) b.update(dt);

            // Spawn obstacle runners
            spawnTimer += dt;
            if (spawnTimer >= spawnDelay) {
                spawnTimer = 0.f;
                runners.emplace_back(sol2Texture, 820.f, groundY);
                spawnDelay = distDelay(rng);
            }
            for (auto& r : runners) r.update(dt);
            runners.erase(
                std::remove_if(runners.begin(), runners.end(),
                    [](const ObstacleRunner& r){ return r.isOffScreen(); }),
                runners.end());

            // Collision player with obstacle runners
            for (auto& r : runners) {
                if (player.getBounds().findIntersection(r.getBounds())) {
                    player.takeHit();
                    if (player.getState() == PlayerState::Dead) {
                        sounds.playMenuMusic();
                        gameOverScreen.setup(GameOverMode::Defeat,
                            player.getScore(), currentLevelNum,
                            currentLevel.getCoinsCollected());
                        gameState = GameState::GameOver;
                    }
                    runners.clear();
                    spawnTimer = 0.f;
                    break;
                }
            }

            // Update level
            currentLevel.update(dt, player.getPosition(), gameBgScrollSpeed);

            // Coin collection
            for (auto& coin : currentLevel.getCoins()) {
                if (!coin.isCollected() &&
                    coin.getBounds().findIntersection(player.getBounds()))
                {
                    coin.collect();
                    player.addScore(50);
                    totalCoinsCollected++;
                    totalScore += 50;
                    sounds.playCoinSound();
                }
            }

            // Remove collected coins
            auto& coins = currentLevel.getCoins();
            coins.erase(
                std::remove_if(coins.begin(), coins.end(),
                    [](const Coin& c){ return c.isReadyForRemoval(); }),
                coins.end());

            // Check if level is complete
            if (currentLevel.isComplete()) {
                const auto& r = currentLevel.getReward();
                player.addScore(r.bonusScore);

                GameOverMode mode = (currentLevelNum >= 3)
                    ? GameOverMode::Victory
                    : GameOverMode::LevelComplete;

                sounds.playMenuMusic();
                RewardInfo ri{r.name, r.description, r.bonusScore, r.bonusLives};
                gameOverScreen.setup(mode, player.getScore(),
                    currentLevelNum, currentLevel.getCoinsCollected(), ri);
                gameState = GameState::GameOver;
            }

            // Update HUD displays
            int collected = currentLevel.getCoinsCollected();
            int total     = currentLevel.getTotalCoins();
            coinsText.setString("Pieces: " + std::to_string(collected)
                                + "/" + std::to_string(total));
            scoreText.setString("Score: " + std::to_string(player.getScore()));
            levelText.setString("Niveau " + std::to_string(currentLevelNum));

            gameOverScreen.update(dt);
        }

        if (gameState == GameState::GameOver)
            gameOverScreen.update(dt);

        // --------------------------------------------------------
        // RENDER EVERYTHING
        // --------------------------------------------------------
        window.clear(sf::Color(10, 10, 30));

        if (gameState == GameState::Menu) {
            window.draw(menuBg1);
            window.draw(menuBg2);
            window.draw(boxPlay);
            window.draw(boxAbout);
            window.draw(boxQuit);
            window.draw(titleText);
            window.draw(btnPlay);
            window.draw(btnAbout);
            window.draw(btnQuit);

        } else if (gameState == GameState::About) {
            window.draw(menuBg1);
            window.draw(menuBg2);
            window.draw(boxAboutBg);
            window.draw(aboutTitle);
            window.draw(aboutText);
            window.draw(boxBack);
            window.draw(btnBack);

        } else if (gameState == GameState::Playing) {
            window.draw(gameBg1);
            window.draw(gameBg2);

            // Draw platforms
            platformManager.draw(window);
            
            // Draw level
            currentLevel.draw(window);
            
            // Draw obstacle runners
            for (auto& r : runners) r.draw(window);
            
            // Draw bullets
            for (auto& b : bullets) b.draw(window);
            
            // Draw player
            player.draw(window);

            // Draw HUD
            window.draw(timerBox);
            window.draw(labelTime);
            window.draw(timerText);
            window.draw(timerBarBG);
            window.draw(timerBarFill);
            for (auto& h : hearts) window.draw(h);
            window.draw(scoreText);
            window.draw(coinsText);
            window.draw(levelText);
            
        } else if (gameState == GameState::GameOver) {
            window.draw(gameBg1);
            window.draw(gameBg2);
            
            currentLevel.draw(window);
            platformManager.draw(window);
            
            for (auto& r : runners) r.draw(window);
            player.draw(window);

            gameOverScreen.draw(window);
        }

        window.display();
    }

    return 0;
}