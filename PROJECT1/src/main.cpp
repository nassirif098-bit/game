#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <iostream>
#include <cmath>
#include <vector>
#include <random>
#include <algorithm>
#include <sstream>
#include "entities/Player.hpp"
#include "entities/Bullet.hpp"
#include "entities/Obstacle.hpp"
#include "entities/ObstacleRunner.hpp"
#include "utils/SoundManager.hpp"
#include "utils/Math.hpp"

enum class GameState {
    Menu,
    About,
    Playing,
    GameOver
};

int main() {

    // ============================================================
    // 1. FENÊTRE
    // ============================================================
    sf::ContextSettings settings;
    settings.antiAliasingLevel = 8;
    sf::RenderWindow window(sf::VideoMode({800, 600}), "My Game",
                            sf::State::Windowed, settings);
    window.setFramerateLimit(60);

    // ============================================================
    // 2. SONS
    // ============================================================
    SoundManager sounds;
    if (!sounds.loadAll()) return -1;
    sounds.playMenuMusic(); // musique dès le lancement

    // ============================================================
    // 3. CHARGEMENT ASSETS
    // ============================================================
    sf::Font font;
    if (!font.openFromFile("Assets/font.ttf")) {
        std::cerr << "Failed to load font\n";
        return -1;
    }

    // textures player
    sf::Texture run1Texture;
    if (!run1Texture.loadFromFile("Assets/run1.png")) {
        std::cerr << "Failed to load run1\n";
        return -1;
    }
    sf::Texture run2Texture;
    if (!run2Texture.loadFromFile("Assets/run2.png")) {
        std::cerr << "Failed to load run2\n";
        return -1;
    }

    // background du jeu — deux sprites pour scroll infini
    sf::Texture bgTexture;
    if (!bgTexture.loadFromFile("Assets/Background.png")) {
        std::cerr << "Failed to load background\n";
        return -1;
    }
    sf::Sprite gameBg1(bgTexture);
    sf::Sprite gameBg2(bgTexture);
    gameBg1.setScale({800.f / bgTexture.getSize().x,
                      600.f / bgTexture.getSize().y});
    gameBg2.setScale({800.f / bgTexture.getSize().x,
                      600.f / bgTexture.getSize().y});
    gameBg1.setPosition({0.f, 0.f});
    gameBg2.setPosition({800.f, 0.f});
    float gameBgScrollX     = 0.f;
    float gameBgScrollSpeed = 200.f;

    // background menu — deux sprites pour scroll infini
    sf::Texture menuBgTexture;
    if (!menuBgTexture.loadFromFile("Assets/menu_bg.png")) {
        std::cerr << "Failed to load menu background\n";
        return -1;
    }
    sf::Sprite menuBg1(menuBgTexture);
    sf::Sprite menuBg2(menuBgTexture);
    menuBg1.setScale({800.f / menuBgTexture.getSize().x,
                      600.f / menuBgTexture.getSize().y});
    menuBg2.setScale({800.f / menuBgTexture.getSize().x,
                      600.f / menuBgTexture.getSize().y});
    menuBg1.setPosition({0.f, 0.f});
    menuBg2.setPosition({800.f, 0.f});
    float bgScrollX     = 0.f;
    float bgScrollSpeed = 40.f;

    // textures obstacles
    sf::Texture sol1Texture;
    if (!sol1Texture.loadFromFile("Assets/sol1.png")) {
        std::cerr << "Failed to load sol1\n";
        return -1;
    }
    sf::Texture sol2Texture;
    if (!sol2Texture.loadFromFile("Assets/sol2.png")) {
        std::cerr << "Failed to load sol2\n";
        return -1;
    }

    // --- Dans la section CHARGEMENT ASSETS ---
    sf::Texture heartTexture;
    if (!heartTexture.loadFromFile("Assets/heart_pixel.png")) { // Assure-toi d'avoir ce fichier
        std::cerr << "Failed to load heart texture\n";
        return -1;
    }
    // ============================================================
    // 4. BOUTONS MENU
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

    sf::Text titleText(font);
    titleText.setString("My Game");
    titleText.setCharacterSize(58);
    titleText.setFillColor(sf::Color(176, 255, 255));
    titleText.setOutlineColor(sf::Color(0, 255, 255));
    titleText.setOutlineThickness(2.f);
    titleText.setPosition({270.f, 82.f});

    sf::Text btnPlay(font);
    btnPlay.setString("Play");
    btnPlay.setCharacterSize(36);
    btnPlay.setFillColor(sf::Color(176, 255, 255));
    btnPlay.setOutlineColor(sf::Color(10, 30, 80));
    btnPlay.setOutlineThickness(1.f);
    btnPlay.setPosition({360.f, 252.f});

    sf::Text btnAbout(font);
    btnAbout.setString("About");
    btnAbout.setCharacterSize(36);
    btnAbout.setFillColor(sf::Color(176, 255, 255));
    btnAbout.setOutlineColor(sf::Color(10, 30, 80));
    btnAbout.setOutlineThickness(1.f);
    btnAbout.setPosition({350.f, 342.f});

    sf::Text btnQuit(font);
    btnQuit.setString("Quit");
    btnQuit.setCharacterSize(36);
    btnQuit.setFillColor(sf::Color(176, 255, 255));
    btnQuit.setOutlineColor(sf::Color(10, 30, 80));
    btnQuit.setOutlineThickness(1.f);
    btnQuit.setPosition({360.f, 432.f});

    // ============================================================
    // 5. PAGE ABOUT
    // ============================================================
    sf::Text aboutTitle(font);
    aboutTitle.setString("About");
    aboutTitle.setCharacterSize(48);
    aboutTitle.setFillColor(sf::Color(220, 180, 255));
    aboutTitle.setOutlineColor(sf::Color::Black);
    aboutTitle.setOutlineThickness(2.f);
    aboutTitle.setPosition({330.f, 40.f});

    sf::RectangleShape boxAboutBg({640.f, 400.f});
    boxAboutBg.setPosition({80.f, 110.f});
    boxAboutBg.setFillColor(sf::Color(10, 10, 30, 210));
    boxAboutBg.setOutlineThickness(2.f);
    boxAboutBg.setOutlineColor(sf::Color(100, 100, 200));

    sf::Text aboutText(font);
    aboutText.setString(
        "--- MISSION ---\n"
        "Reach the bunker before time runs out!\n\n"
        "> CONTROLS\n"
        "  [Right]  Move Forward\n"
        "  [Left]   Move Backward\n"
        "  [Up]     Jump\n\n"
        "--- RULES ---\n"
        "Avoid the obstacles!\n"
        "1st Hit: Wounded | 2nd Hit: Dead"
    );
    aboutText.setCharacterSize(22);
    aboutText.setFillColor(sf::Color(200, 200, 255));
    aboutText.setPosition({100.f, 125.f});

    sf::RectangleShape boxBack({160.f, 45.f});
    boxBack.setPosition({25.f, 528.f});
    boxBack.setFillColor(sf::Color(10, 10, 30, 210));
    boxBack.setOutlineThickness(2.f);
    boxBack.setOutlineColor(sf::Color(100, 100, 200));

    sf::Text btnBack(font);
    btnBack.setString("<- Back");
    btnBack.setCharacterSize(28);
    btnBack.setFillColor(sf::Color(255, 180, 180));
    btnBack.setPosition({32.f, 534.f});

    // ============================================================
    // 6. HUD — timer + vies
    // ============================================================

    // --- NOUVEAU TIMER DESIGN ---
    // Fond principal (plus stylé)
    sf::RectangleShape timerBox({180.f, 45.f});
    timerBox.setPosition({310.f, 15.f});
    timerBox.setFillColor(sf::Color(20, 25, 45, 230)); // Bleu très foncé semi-transparent
    timerBox.setOutlineThickness(3.f);
    timerBox.setOutlineColor(sf::Color(0, 180, 255)); // Bordure néon
    timerBox.setOrigin({0.f, 0.f});

    // Petit indicateur visuel (une icône ou un texte "TIME")
    sf::Text labelTime(font, "REMAINING", 14);
    labelTime.setPosition({310.f, 0.f});
    labelTime.setFillColor(sf::Color(0, 180, 255));

    sf::Text timerText(font);
    timerText.setCharacterSize(32);
    timerText.setFillColor(sf::Color::White);
    timerText.setOutlineColor(sf::Color::Black);
    timerText.setOutlineThickness(2.f);
    timerText.setPosition({335.f, 18.f}); // Centré dans la box

    // --- BARRE DE PROGRESSION DU TIMER ---

    // 1. Le fond de la barre (contour vide)
    sf::RectangleShape timerBarBG({200.f, 15.f});
    timerBarBG.setPosition({300.f, 65.f}); // Juste en dessous du texte du timer
    timerBarBG.setFillColor(sf::Color(50, 50, 50, 150)); // Gris transparent
    timerBarBG.setOutlineThickness(2.f);
    timerBarBG.setOutlineColor(sf::Color::White);

    // 2. La partie qui se remplit (le bleu)
    sf::RectangleShape timerBarFill({200.f, 15.f});
    timerBarFill.setPosition({300.f, 65.f});
    timerBarFill.setFillColor(sf::Color(0, 150, 255)); // Bleu au départ

// --- Dans la section 6. HUD ---
    std::vector<sf::Sprite> hearts;
    for (int i = 0; i < 3; i++) {
        sf::Sprite heart(heartTexture);
        
        // Ajuste la taille si ton image est trop grande ou trop petite
        // Exemple : heart.setScale({2.f, 2.f}); 
        heart.setScale({0.5f, 0.5f}); // Ajuste selon la taille de ton image
        heart.setPosition({15.f + i * 40.f, 15.f}); // Espacement de 40px
        hearts.push_back(heart);
    }

    // ============================================================
    // 7. GAME OVER SCREEN
    // ============================================================
    sf::RectangleShape gameOverBox({500.f, 200.f});
    gameOverBox.setPosition({150.f, 180.f});
    gameOverBox.setFillColor(sf::Color(0, 0, 0, 180));
    gameOverBox.setOutlineThickness(3.f);
    gameOverBox.setOutlineColor(sf::Color(220, 50, 50));

    sf::Text gameOverText(font);
    gameOverText.setString("GAME OVER");
    gameOverText.setCharacterSize(60);
    gameOverText.setFillColor(sf::Color(220, 50, 50));
    gameOverText.setOutlineColor(sf::Color::Black);
    gameOverText.setOutlineThickness(3.f);
    gameOverText.setPosition({165.f, 200.f});

    sf::Text restartText(font);
    restartText.setString("Click to restart");
    restartText.setCharacterSize(28);
    restartText.setFillColor(sf::Color::White);
    restartText.setOutlineColor(sf::Color::Black);
    restartText.setOutlineThickness(1.f);
    restartText.setPosition({265.f, 310.f});

    // ============================================================
    // 8. ENTITÉS
    // ============================================================
    Player player(run1Texture, run2Texture, sounds);
    Bullet bullet;

    // ============================================================
    // 9. MAP
    // ============================================================
    std::vector<Obstacle> obstacles;
    obstacles.emplace_back(0.f, 520.f, 800.f, 20.f, false); // sol invisible

    // ============================================================
    // 10. OBSTACLES RUNNER
    // ============================================================
    std::vector<ObstacleRunner> runners;
    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int>    distType(0, 1);
    std::uniform_real_distribution<float> distDelay(1.5f, 3.5f);
    float spawnTimer = 0.f;
    float spawnDelay = 2.f;
    float groundY    = 460.f;

    // ============================================================
    // 11. VARIABLES DE JEU
    // ============================================================
    GameState state      = GameState::Menu;
    float     pulseTimer = 0.f;
    float     gameTimer  = 60.f; // 60 secondes pour finir

    sf::Clock clock;

    // ============================================================
    // 12. GAME LOOP
    // ============================================================
    while (window.isOpen()) {
        float dt = clock.restart().asSeconds();

        // --------------------------------------------------------
        // EVENTS
        // --------------------------------------------------------
        while (const std::optional event = window.pollEvent()) {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* click = event->getIf<sf::Event::MouseButtonPressed>()) {
                sf::Vector2f mouse = {
                    (float)click->position.x,
                    (float)click->position.y
                };

                // menu principal
                if (state == GameState::Menu) {
                    if (boxPlay.getGlobalBounds().contains(mouse)) {
                        player.reset();
                        bullet.deactivate();
                        runners.clear();
                        spawnTimer = 0.f;
                        gameTimer  = 60.f;
                        sounds.stopMenuMusic();
                        state = GameState::Playing;
                    }
                    if (boxAbout.getGlobalBounds().contains(mouse))
                        state = GameState::About;
                    if (boxQuit.getGlobalBounds().contains(mouse))
                        window.close();
                }

                // page about
                if (state == GameState::About) {
                    if (boxBack.getGlobalBounds().contains(mouse))
                        state = GameState::Menu;
                }

                // game over → restart
                if (state == GameState::GameOver) {
                    player.reset();
                    bullet.deactivate();
                    runners.clear();
                    spawnTimer = 0.f;
                    gameTimer  = 60.f;
                    sounds.stopMenuMusic();
                    state = GameState::Playing;
                }
            }

            if (const auto* key = event->getIf<sf::Event::KeyPressed>()) {
                if (key->code == sf::Keyboard::Key::Escape) {
                    sounds.playMenuMusic();
                    state = GameState::Menu;
                }
            }
        }

        // --------------------------------------------------------
        // UPDATE
        // --------------------------------------------------------

        // scroll background menu
        if (state == GameState::Menu || state == GameState::About) {
            bgScrollX -= bgScrollSpeed * dt;
            if (bgScrollX <= -800.f) bgScrollX = 0.f;
            menuBg1.setPosition({bgScrollX, 0.f});
            menuBg2.setPosition({bgScrollX + 800.f, 0.f});

            if (!sounds.isMenuPlaying())
                sounds.playMenuMusic();
        }

        // animation pulse boutons
        if (state == GameState::Menu) {
            pulseTimer += dt;
            boxPlay.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f));
            boxAbout.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f + 1.f));
            boxQuit.setOutlineThickness(2.f + 1.f * std::sin(pulseTimer * 2.f + 2.f));
        }

        // logique du jeu
        if (state == GameState::Playing) {

            player.handleInput(dt, obstacles);

            // timer décrémente
            gameTimer -= dt;
            // --- DANS IF (STATE == GAMESTATE::PLAYING) ---

            // Calcul du ratio (60.f est ton temps de départ)
            float timerRatio = gameTimer / 60.f; 

            // On diminue la largeur de la barre (200.f est la largeur max)
            timerBarFill.setSize({ 200.f * timerRatio, 15.f });

            // Changement de couleur à 10 secondes
            if (gameTimer <= 10.f) {
                timerBarFill.setFillColor(sf::Color(255, 50, 50)); // Rouge alerte
                
                // Optionnel : petit effet de clignotement pour le rouge
                if (std::sin(pulseTimer * 10.f) > 0) {
                    timerBarFill.setFillColor(sf::Color(255, 150, 150)); // Rouge clair
                }
            } else {
                timerBarFill.setFillColor(sf::Color(0, 150, 255)); // Bleu normal
            }

            if (gameTimer < 0.f) gameTimer = 0.f;

            // update texte timer
            std::ostringstream ss;
            int secs = (int)gameTimer;
            ss << "TIME  " << (secs < 10 ? "0" : "") << secs;
            timerText.setString(ss.str());

            // --- EFFET DE STRESS ---
            if (gameTimer <= 10.f) {
                // Clignotement rouge/blanc
                float flash = std::abs(std::sin(pulseTimer * 10.f)); 
                timerText.setFillColor(flash > 0.5f ? sf::Color::Red : sf::Color::White);
                
                // Petit effet de vibration (shake)
                float shake = (std::rand() % 5) - 2;
                timerText.setPosition({335.f + shake, 18.f + shake});
                
                // La bordure de la box devient rouge
                timerBox.setOutlineColor(sf::Color::Red);
            } else {
                timerText.setFillColor(sf::Color::White);
                timerBox.setOutlineColor(sf::Color(0, 180, 255));
                timerText.setPosition({335.f, 18.f});
            }
            // timer écoulé → Game Over
            if (gameTimer <= 0.f) {
                state = GameState::GameOver;
                sounds.playMenuMusic();
            }
            // Update de l'état des cœurs
            for (int i = 0; i < 3; i++) {
                if (i < player.getLives()) {
                    // Cœur plein (couleur normale)
                    hearts[i].setColor(sf::Color::White); 
                } else {
                    // Cœur vide (gris ou transparent)
                    hearts[i].setColor(sf::Color(50, 50, 50, 150)); 
                }
            }
            // scroll background
            bool movingRight = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);
            if (movingRight) {
                gameBgScrollX -= gameBgScrollSpeed * dt;
                if (gameBgScrollX <= -800.f) gameBgScrollX = 0.f;
                gameBg1.setPosition({gameBgScrollX, 0.f});
                gameBg2.setPosition({gameBgScrollX + 800.f, 0.f});
            }

            // spawn obstacles
            spawnTimer += dt;
            if (spawnTimer >= spawnDelay) {
                spawnTimer = 0.f;
                sf::Texture& chosen =
                    (distType(rng) == 0) ? sol1Texture : sol2Texture;
                runners.emplace_back(chosen, ObstacleType::Ground, 820.f, groundY);
                spawnDelay = distDelay(rng);
            }

            // déplace obstacles toujours (endless runner)
            for (auto& r : runners) r.update(dt);

            // supprime obstacles sortis
            runners.erase(
                std::remove_if(runners.begin(), runners.end(),
                    [](const ObstacleRunner& r) { return r.isOffScreen(); }),
                runners.end()
            );

            // collision player / obstacle
            for (auto& r : runners) {
                if (player.getBounds().findIntersection(r.getBounds())) {
                    player.takeHit();

                    if (player.getState() == PlayerState::Dead) {
                        state = GameState::GameOver;
                        sounds.playMenuMusic();
                    }

                    runners.clear();
                    spawnTimer = 0.f;
                    break;
                }
            }
        }

        // --------------------------------------------------------
        // RENDER
        // --------------------------------------------------------
        window.clear(sf::Color(10, 10, 30));

        if (state == GameState::Menu) {
            window.draw(menuBg1);
            window.draw(menuBg2);
            window.draw(boxPlay);
            window.draw(boxAbout);
            window.draw(boxQuit);
            window.draw(titleText);
            window.draw(btnPlay);
            window.draw(btnAbout);
            window.draw(btnQuit);

        } else if (state == GameState::About) {
            window.draw(menuBg1);
            window.draw(menuBg2);
            window.draw(boxAboutBg);
            window.draw(aboutTitle);
            window.draw(aboutText);
            window.draw(boxBack);
            window.draw(btnBack);

        } else if (state == GameState::Playing) {
            window.draw(gameBg1);
            window.draw(gameBg2);
            for (auto& obs : obstacles) obs.draw(window);
            for (auto& r : runners) r.draw(window);
            player.draw(window);
            bullet.draw(window);
            // HUD devant tout
            window.draw(timerBox);
            window.draw(timerText);
            window.draw(labelTime);
           // --- DANS LE RENDER (STATE == PLAYING) ---
            window.draw(timerBarBG);   // Dessine le contour gris
            window.draw(timerBarFill); // Dessine la barre bleue/rouge par-dessus
            
            for (auto& h : hearts) window.draw(h);

        } else if (state == GameState::GameOver) {
            window.draw(gameBg1);
            window.draw(gameBg2);
            window.draw(gameOverBox);
            window.draw(gameOverText);
            window.draw(restartText);
        }

        window.display();
    }

    return 0;
}