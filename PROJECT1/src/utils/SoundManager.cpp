#include "SoundManager.hpp"
#include <iostream>

bool SoundManager::loadAll() {

    if (!runBuffer.loadFromFile("Assets/run.wav")) {
        std::cerr << "Failed to load run.wav\n";
        return false;
    }
    // crée le Sound APRÈS avoir chargé le buffer
    runSound = std::make_unique<sf::Sound>(runBuffer);
    runSound->setLooping(true);  // SFML 3 : setLooping au lieu de setLoop
    runSound->setVolume(60.f);

    if (!hurtBuffer.loadFromFile("Assets/hurt.wav")) {
        std::cerr << "Failed to load hurt.wav\n";
        return false;
    }
    hurtSound = std::make_unique<sf::Sound>(hurtBuffer);
    hurtSound->setVolume(100.f);

    if (!menuMusic.openFromFile("Assets/menu.wav")) {
        std::cerr << "Failed to load menu.wav\n";
        return false;
    }
    menuMusic.setLooping(true); // SFML 3 : setLooping au lieu de setLoop
    menuMusic.setVolume(50.f);

    return true;
}

void SoundManager::playRun() {
    if (runSound && runSound->getStatus() != sf::Sound::Status::Playing)
        runSound->play();
}

void SoundManager::stopRun() {
    if (runSound && runSound->getStatus() == sf::Sound::Status::Playing)
        runSound->stop();
}

void SoundManager::playHurt() {
    if (hurtSound) hurtSound->play();
}

bool SoundManager::isRunning() const {
    return runSound && runSound->getStatus() == sf::Sound::Status::Playing;
}

void SoundManager::playMenuMusic() {
    if (menuMusic.getStatus() != sf::Music::Status::Playing)
        menuMusic.play();
}

void SoundManager::stopMenuMusic() {
    menuMusic.stop();
}

bool SoundManager::isMenuPlaying() const {
    return menuMusic.getStatus() == sf::Music::Status::Playing;
}