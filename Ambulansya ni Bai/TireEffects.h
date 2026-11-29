#pragma once

#include <SFML/Graphics.hpp>
#include <random>
#include <vector>

struct SkidSegment {
    sf::Vector2f a;
    sf::Vector2f b;
    float life;
};

struct Smoke {
    sf::Vector2f pos;
    sf::Vector2f vel;
    float life;
    float maxLife;
    float size;
};

class TireEffects {
public:
    TireEffects();

    void update(float dt, bool skidding, sf::Vector2f wheelLeft, sf::Vector2f wheelRight);
    void drawSkids(sf::RenderTarget& target) const;
    void drawSmoke(sf::RenderTarget& target) const;

private:
    std::vector<SkidSegment> skids;
    std::vector<Smoke> smokes;
    sf::VertexArray skidVA;
    mutable sf::CircleShape puff;

    std::mt19937 rng;
    std::uniform_real_distribution<float> rnd;

    sf::Vector2f lastL;
    sf::Vector2f lastR;
    bool wasSkidding = false;
    float smokeTimer = 0.0f;
};
