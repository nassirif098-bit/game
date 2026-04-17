#pragma once
#include <SFML/Audio.hpp>
#include <memory>

class SoundManager {
public:
    bool loadAll();

    void playRun();
    void stopRun();
    void playHurt();
    bool isRunning() const;

    void playMenuMusic();
    void stopMenuMusic();
    bool isMenuPlaying() const;

private:
    sf::SoundBuffer runBuffer;
    sf::SoundBuffer hurtBuffer;

    // pointeurs — initialisés après chargement des buffers
    std::unique_ptr<sf::Sound> runSound;
    std::unique_ptr<sf::Sound> hurtSound;

    sf::Music menuMusic;
};