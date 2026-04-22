void SoundManager::playCoinSound() {
    if (coinSound.getStatus() != sf::Sound::Playing) {
        coinSound.play();
    }
