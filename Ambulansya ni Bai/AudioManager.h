#pragma once

#include <SFML/Audio.hpp>
#include <optional>

class AudioManager {
public:
    bool init();

    void updateSiren(bool active);
    void playTurbo();
    void playCrash();
    void playNearMiss(int flowMultiplier);
    void playPickup();
    void playDeliver();
    void playMonitorBeep();

private:
    sf::SoundBuffer sirenBuf;
    sf::SoundBuffer turboBuf;
    sf::SoundBuffer crashBuf;
    sf::SoundBuffer nearMissBuf;
    sf::SoundBuffer pickupBuf;
    sf::SoundBuffer deliverBuf;
    sf::SoundBuffer beepBuf;

    std::optional<sf::Sound> sirenSound;
    std::optional<sf::Sound> turboSound;
    std::optional<sf::Sound> crashSound;
    std::optional<sf::Sound> nearMissSound;
    std::optional<sf::Sound> pickupSound;
    std::optional<sf::Sound> deliverSound;
    std::optional<sf::Sound> beepSound;

    bool initialized = false;
};
