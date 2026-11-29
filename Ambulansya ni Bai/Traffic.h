#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <string>
#include <vector>

enum class SignalState {
    Green,
    Yellow,
    Red
};

struct Intersection {
    int tileX = 0;
    int tileY = 0;
    float timer = 0.0f;

    SignalState getNS() const;
    SignalState getEW() const;
};

enum class DriverPersonality {
    Yielder,
    Panicker,
    Stubborn
};

struct NpcVehicle {
    std::size_t texIndex = 0;
    sf::Vector2f posPx;
    float angle = 0.0f;
    float speed = 0.0f;
    float maxSpeed = 160.0f;
    float lengthPx = 76.0f;
    float widthPx = 40.0f;
    int dirX = 1;
    int dirY = 0;
    int laneTile = 0;
    int plannedTurn = 0;
    int lastCrossX = -1;
    int lastCrossY = -1;
    DriverPersonality personality = DriverPersonality::Yielder;
    float laneOffsetPx = 0.0f;
    float nearMissCooldown = 0.0f;
    bool brakingHard = false;
};

struct Pedestrian {
    std::size_t spriteIndex = 0;
    sf::Vector2f posPx;
    int dirX = 1;
    int dirY = 0;
    float speed = 44.0f;
    float animPhase = 0.0f;
    bool walking = true;
};

class Traffic {
public:
    bool init(const std::string& mapPath, const std::vector<sf::FloatRect>& staticColliders);
    void update(float dt, sf::Vector2f ambPosPx, bool sirenEnabled = true);

    int collectNearMisses(sf::Vector2f ambPosPx, float ambSpeedMps);
    sf::Vector2f pickPickupSpot(unsigned int runSeed, const std::vector<sf::Vector2f>& avoidPositions) const;
    sf::Vector2f stepRivalOnRoads(sf::Vector2f posPx, sf::Vector2f targetPx, float speedPx, float dt, int& dirX, int& dirY, float& angleRad, sf::Vector2f playerPosPx, bool* outCrashed = nullptr, bool* outDrifting = nullptr) const;

    void drawPedestrians(sf::RenderTarget& target) const;
    void drawVehicles(sf::RenderTarget& target) const;
    void drawSignals(sf::RenderTarget& target) const;

    std::vector<sf::FloatRect> getVehicleColliders() const;

private:
    int tileAt(int x, int y) const;
    bool isWalkablePedTile(int x, int y) const;
    bool isBlockedByCollider(sf::Vector2f posPx, float radiusPx) const;
    const Intersection* findIntersectionAt(int tx, int ty) const;
    SignalState signalForDirection(const Intersection& inter, int dirX, int dirY) const;
    void pickNewPedDir(Pedestrian& p, unsigned int seed);

    int mapW = 0;
    int mapH = 0;
    std::vector<std::vector<int>> ground;
    std::vector<sf::FloatRect> colliders;

    std::array<sf::Texture, 6> vehicleTextures;
    sf::Texture npcTexture;

    std::array<std::array<std::array<sf::IntRect, 4>, 3>, 8> npcWalkFrames;
    std::vector<Intersection> intersections;
    std::vector<NpcVehicle> vehicles;
    std::vector<Pedestrian> pedestrians;

    std::vector<int> horizBoulevards;
    std::vector<int> vertAvenues;

    mutable std::vector<int> rivalBfsDist;
    mutable int lastBfsGx = -1;
    mutable int lastBfsGy = -1;
};
