#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <cmath>
#include <string>
#include <vector>

class Amb {
public:
    Amb(const sf::Texture& texture, sf::Vector2f startPosMeters, float startAngle);

    void setSirenAssets(const sf::Texture* tex, const std::array<sf::IntRect, 5>& frames);
    void setTurboAssets(const sf::Texture* tex, const std::array<sf::IntRect, 4>& frames);
    void toggleSiren() { sirenEnabled = !sirenEnabled; }
    bool isSirenEnabled() const { return sirenEnabled; }

    void handleInput();
    void update(float dt);
    float resolveCollision(const std::vector<sf::FloatRect>& obstacles, sf::FloatRect worldBounds);
    void draw(sf::RenderTarget& target) const;

    void addBoost(float amount);
    void setLimpMode(bool limp) { limpMode = limp; }
    float getBoostMeter() const { return boostMeter; }
    bool isBoosting() const { return boostTimer > 0.0f; }
    bool isLimpMode() const { return limpMode; }

    sf::Vector2f wheelPos(float back, float side) const;
    sf::Vector2f getPositionPixels() const;
    float getSpeedMetersPerSec() const { return std::hypot(vel.x, vel.y); }
    bool isSkidding() const { return skidding; }

private:
    sf::Vector2f pos;
    sf::Vector2f vel;
    float angle = 0.0f;
    float angularVel = 0.0f;
    float steer = 0.0f;
    float steerTarget = 0.0f;
    float throttle = 0.0f;
    bool handbrake = false;
    bool skidding = false;
    float slip = 0.0f;

    bool sirenEnabled = true;
    float sirenTimer = 0.0f;
    float boostMeter = 50.0f;
    float boostTimer = 0.0f;
    float boostAnimTimer = 0.0f;
    bool boostPressed = false;
    bool limpMode = false;
    const sf::Texture* sirenTexture = nullptr;
    std::array<sf::IntRect, 5> sirenFrames{};
    const sf::Texture* turboTexture = nullptr;
    std::array<sf::IntRect, 4> turboFrames{};

    sf::Sprite sprite;
};
