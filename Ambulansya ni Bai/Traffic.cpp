#include "Traffic.h"
#include "Constants.h"

#include <nlohmann/json.hpp>
#include <algorithm>
#include <cmath>
#include <fstream>
#include <queue>

namespace {
    constexpr float TILE_SIZE = 96.0f;
    constexpr float CYCLE_DURATION = 14.0f;

    unsigned int hashStep(unsigned int s)
    {
        s ^= s << 13;
        s ^= s >> 17;
        s ^= s << 5;
        return s;
    }

    sf::Color signalColor(SignalState st)
    {
        switch (st) {
            case SignalState::Green:  return sf::Color(60, 235, 110);
            case SignalState::Yellow: return sf::Color(250, 210, 55);
            case SignalState::Red:    return sf::Color(240, 60, 60);
        }
        return sf::Color::Red;
    }
}

SignalState Intersection::getEW() const
{
    const float t = std::fmod(timer, CYCLE_DURATION);
    if (t < 5.5f) return SignalState::Green;
    if (t < 7.0f) return SignalState::Yellow;
    return SignalState::Red;
}

SignalState Intersection::getNS() const
{
    const float t = std::fmod(timer, CYCLE_DURATION);
    if (t < 7.0f) return SignalState::Red;
    if (t < 12.5f) return SignalState::Green;
    return SignalState::Yellow;
}

int Traffic::tileAt(int x, int y) const
{
    if (x < 0 || y < 0 || x >= mapW || y >= mapH) return -1;
    return ground[y][x];
}

bool Traffic::isWalkablePedTile(int x, int y) const
{
    const int id = tileAt(x, y);
    return id == 0 || id == 4 || id == 6 || id == 8;
}

static bool isDrivableRoadId(int id)
{
    return id == 1 || id == 2 || id == 3 || id == 4;
}

bool Traffic::isBlockedByCollider(sf::Vector2f posPx, float radiusPx) const
{
    for (const auto& r : colliders) {
        const float cx = std::clamp(posPx.x, r.position.x, r.position.x + r.size.x);
        const float cy = std::clamp(posPx.y, r.position.y, r.position.y + r.size.y);
        const float dx = posPx.x - cx;
        const float dy = posPx.y - cy;
        if (dx * dx + dy * dy < radiusPx * radiusPx)
            return true;
    }
    return false;
}

const Intersection* Traffic::findIntersectionAt(int tx, int ty) const
{
    for (const auto& inter : intersections) {
        if (tx >= inter.tileX && tx <= inter.tileX + 1 &&
            ty >= inter.tileY && ty <= inter.tileY + 1) {
            return &inter;
        }
    }
    return nullptr;
}

SignalState Traffic::signalForDirection(const Intersection& inter, int dirX, int dirY) const
{
    return (dirX != 0) ? inter.getEW() : inter.getNS();
}

void Traffic::pickNewPedDir(Pedestrian& p, unsigned int seed)
{
    constexpr std::array<std::pair<int, int>, 4> dirs = { { {1,0}, {-1,0}, {0,1}, {0,-1} } };
    const int tx = static_cast<int>(std::floor(p.posPx.x / TILE_SIZE));
    const int ty = static_cast<int>(std::floor(p.posPx.y / TILE_SIZE));

    auto canWalkDir = [&](int dx, int dy) {
        if (!isWalkablePedTile(tx + dx, ty + dy))
            return false;
        const sf::Vector2f probe(
            (tx + dx + 0.5f) * TILE_SIZE,
            (ty + dy + 0.5f) * TILE_SIZE
        );
        return !isBlockedByCollider(probe, 24.0f);
    };

    std::vector<std::pair<int, int>> valid;
    for (const auto& d : dirs) {
        if (d.first == -p.dirX && d.second == -p.dirY) continue;
        if (canWalkDir(d.first, d.second))
            valid.push_back(d);
    }
    if (valid.empty()) {
        for (const auto& d : dirs) {
            if (canWalkDir(d.first, d.second))
                valid.push_back(d);
        }
    }
    if (valid.empty()) {
        if (isWalkablePedTile(tx - p.dirX, ty - p.dirY)) {
            p.dirX = -p.dirX;
            p.dirY = -p.dirY;
        }
        return;
    }
    const auto chosen = valid[seed % valid.size()];
    p.dirX = chosen.first;
    p.dirY = chosen.second;
}

bool Traffic::init(const std::string& mapPath, const std::vector<sf::FloatRect>& staticColliders)
{
    colliders = staticColliders;
    intersections.clear();
    vehicles.clear();
    pedestrians.clear();
    horizBoulevards.clear();
    vertAvenues.clear();

    const std::array<std::string, 6> texPaths = {
        "Assets/Vehicles/car1.png",
        "Assets/Vehicles/car3.png",
        "Assets/Vehicles/car4.png",
        "Assets/Vehicles/truck.png",
        "Assets/Vehicles/out/sprites/car_red.png",
        "Assets/Vehicles/out/sprites/car_yellow.png"
    };
    for (std::size_t i = 0; i < texPaths.size(); ++i) {
        if (!vehicleTextures[i].loadFromFile(texPaths[i]))
            return false;
        vehicleTextures[i].setSmooth(i < 4);
    }

    if (!npcTexture.loadFromFile("Assets/Characters/npc_out/npc_sprites.png"))
        return false;
    npcTexture.setSmooth(false);

    {
        std::ifstream f("Assets/Characters/npc_out/npc_sprites.json");
        if (!f) return false;
        nlohmann::json sheetJson = nlohmann::json::parse(f);
        const auto& framesObj = sheetJson["frames"];
        static constexpr std::array<const char*, 3> dirTags = { "d", "u", "s" };
        for (int c = 0; c < 8; ++c) {
            for (int d = 0; d < 3; ++d) {
                for (int w = 0; w < 4; ++w) {
                    const std::string key = "npc" + std::to_string(c) + "_" + dirTags[d] + "_" + std::to_string(w);
                    if (!framesObj.contains(key)) return false;
                    const auto& fr = framesObj[key]["frame"];
                    npcWalkFrames[c][d][w] = sf::IntRect(
                        { fr["x"].get<int>(), fr["y"].get<int>() },
                        { fr["w"].get<int>(), fr["h"].get<int>() }
                    );
                }
            }
        }
    }

    std::ifstream mapFile(mapPath);
    if (!mapFile) return false;
    nlohmann::json mapJson = nlohmann::json::parse(mapFile);

    mapW = mapJson["width"].get<int>();
    mapH = mapJson["height"].get<int>();
    ground.assign(mapH, std::vector<int>(mapW, 0));
    for (int y = 0; y < mapH; ++y) {
        for (int x = 0; x < mapW; ++x) {
            ground[y][x] = mapJson["ground_layer"][y][x].get<int>();
        }
    }

    for (int y = 0; y < mapH - 1; ++y) {
        for (int x = 0; x < mapW - 1; ++x) {
            if (tileAt(x, y) == 3 && tileAt(x - 1, y) != 3 && tileAt(x, y - 1) != 3) {
                Intersection inter;
                inter.tileX = x;
                inter.tileY = y;
                inter.timer = std::fmod((x * 0.7f + y * 1.1f), CYCLE_DURATION);
                intersections.push_back(inter);

                if (std::find(horizBoulevards.begin(), horizBoulevards.end(), y) == horizBoulevards.end())
                    horizBoulevards.push_back(y);
                if (std::find(vertAvenues.begin(), vertAvenues.end(), x) == vertAvenues.end())
                    vertAvenues.push_back(x);
            }
        }
    }

    unsigned int rng = 1337u;
    const sf::Vector2f ambSpawnPx(17.0f * TILE_SIZE, 23.5f * TILE_SIZE);

    auto spawnVehicle = [&](int dirX, int dirY, int laneTile, float alongPx) {
        rng = hashStep(rng);
        NpcVehicle v;
        v.texIndex = rng % 6;
        v.dirX = dirX;
        v.dirY = dirY;
        v.laneTile = laneTile;

        if (dirX != 0) {
            v.posPx = { alongPx, (laneTile + 0.5f) * TILE_SIZE };
            v.angle = (dirX > 0) ? 0.0f : Constants::PI;
        } else {
            v.posPx = { (laneTile + 0.5f) * TILE_SIZE, alongPx };
            v.angle = (dirY > 0) ? (Constants::PI * 0.5f) : (-Constants::PI * 0.5f);
        }

        const int stx = static_cast<int>(std::floor(v.posPx.x / TILE_SIZE));
        const int sty = static_cast<int>(std::floor(v.posPx.y / TILE_SIZE));
        if (!isDrivableRoadId(tileAt(stx, sty)) || isBlockedByCollider(v.posPx, 28.0f))
            return;

        const bool isTruck = (v.texIndex == 3);
        v.lengthPx = isTruck ? 104.0f : 74.0f;
        v.widthPx = isTruck ? 44.0f : 38.0f;
        v.maxSpeed = isTruck ? (125.0f + (rng % 25)) : (155.0f + (rng % 45));
        v.speed = v.maxSpeed * 0.7f;
        v.personality = isTruck
            ? DriverPersonality::Stubborn
            : ((rng % 10 < 4) ? DriverPersonality::Yielder
                : (rng % 10 < 6) ? DriverPersonality::Panicker
                : DriverPersonality::Stubborn);

        const float dxA = v.posPx.x - ambSpawnPx.x;
        const float dyA = v.posPx.y - ambSpawnPx.y;
        if (dxA * dxA + dyA * dyA < 180.0f * 180.0f) return;

        for (const auto& other : vehicles) {
            const float dx = v.posPx.x - other.posPx.x;
            const float dy = v.posPx.y - other.posPx.y;
            if (dx * dx + dy * dy < 170.0f * 170.0f) return;
        }
        vehicles.push_back(v);
    };

    for (std::size_t i = 0; i < horizBoulevards.size(); ++i) {
        const int y = horizBoulevards[i];

        for (int k = 0; k < 3; ++k) {
            spawnVehicle(-1, 0, y, (8.0f + k * 19.0f + i * 3.0f) * TILE_SIZE);
            spawnVehicle(1, 0, y + 1, (4.0f + k * 19.0f + i * 2.0f) * TILE_SIZE);
        }
    }
    for (std::size_t i = 0; i < vertAvenues.size(); ++i) {
        const int x = vertAvenues[i];

        for (int k = 0; k < 2; ++k) {
            spawnVehicle(0, 1, x, (7.0f + k * 21.0f + i * 3.0f) * TILE_SIZE);
            spawnVehicle(0, -1, x + 1, (14.0f + k * 20.0f + i * 2.0f) * TILE_SIZE);
        }
    }

    for (int attempt = 0; attempt < 400 && pedestrians.size() < 42; ++attempt) {
        rng = hashStep(rng);
        const int tx = 1 + static_cast<int>(rng % (mapW - 2));
        rng = hashStep(rng);
        const int ty = 3 + static_cast<int>(rng % (mapH - 4));
        if (tileAt(tx, ty) != 0 && tileAt(tx, ty) != 8) continue;

        const sf::Vector2f pPos((tx + 0.5f) * TILE_SIZE, (ty + 0.5f) * TILE_SIZE);
        if (isBlockedByCollider(pPos, 24.0f)) continue;

        Pedestrian p;
        p.spriteIndex = pedestrians.size() % npcWalkFrames.size();
        p.posPx = pPos;
        p.speed = 38.0f + static_cast<float>(rng % 16);
        p.animPhase = static_cast<float>(rng % 100) * 0.06f;
        pickNewPedDir(p, rng);
        pedestrians.push_back(p);
    }

    return true;
}

void Traffic::update(float dt, sf::Vector2f ambPosPx, bool sirenEnabled)
{
    for (auto& inter : intersections) {
        inter.timer = std::fmod(inter.timer + dt, CYCLE_DURATION);
    }

    const float worldW = mapW * TILE_SIZE;
    const float worldH = mapH * TILE_SIZE;

    for (std::size_t i = 0; i < vehicles.size(); ++i) {
        auto& v = vehicles[i];
        v.nearMissCooldown = std::max(0.0f, v.nearMissCooldown - dt);
        v.brakingHard = false;
        bool mustStop = false;
        float desiredSpeed = v.maxSpeed;
        float targetOffset = 0.0f;

        if (sirenEnabled) {
            const sf::Vector2f fwd(static_cast<float>(v.dirX), static_cast<float>(v.dirY));
            const sf::Vector2f side(-fwd.y, fwd.x);
            const sf::Vector2f toAmb = ambPosPx - v.posPx;
            const float along = Constants::dot(toAmb, fwd);
            const float lat = std::abs(Constants::dot(toAmb, side));

            if (along < -20.0f && along > -210.0f && lat < 56.0f) {
                if (v.personality == DriverPersonality::Yielder) {
                    targetOffset = 6.5f;
                    desiredSpeed = std::min(desiredSpeed, v.maxSpeed * 0.65f);
                } else if (v.personality == DriverPersonality::Panicker && along > -150.0f) {
                    mustStop = true;
                    v.brakingHard = true;
                }
            }
        }
        v.laneOffsetPx += (targetOffset - v.laneOffsetPx) * std::min(1.0f, 5.0f * dt);

        const int tx = static_cast<int>(std::floor(v.posPx.x / TILE_SIZE));
        const int ty = static_cast<int>(std::floor(v.posPx.y / TILE_SIZE));

        const sf::Vector2f fwd(static_cast<float>(v.dirX), static_cast<float>(v.dirY));
        const sf::Vector2f side(-fwd.y, fwd.x);
        const bool currentlyInIntersection = (tileAt(tx, ty) == 3);

        for (int step = 1; step <= 2; ++step) {
            const int nx = tx + v.dirX * step;
            const int ny = ty + v.dirY * step;
            if (tileAt(nx, ny) == 3) {
                if (const Intersection* inter = findIntersectionAt(nx, ny)) {
                    const SignalState sig = signalForDirection(*inter, v.dirX, v.dirY);
                    const float stopLine = (v.dirX > 0) ? (inter->tileX - 0.65f) * TILE_SIZE
                        : (v.dirX < 0) ? (inter->tileX + 2.65f) * TILE_SIZE
                        : (v.dirY > 0) ? (inter->tileY - 0.65f) * TILE_SIZE
                        : (inter->tileY + 2.65f) * TILE_SIZE;
                    const float dist = (v.dirX != 0)
                        ? (stopLine - v.posPx.x) * v.dirX
                        : (stopLine - v.posPx.y) * v.dirY;

                    bool boxBlocked = false;
                    if (!currentlyInIntersection && sig == SignalState::Green && dist > -8.0f && dist < 110.0f) {
                        for (std::size_t j = 0; j < vehicles.size(); ++j) {
                            if (i == j) continue;
                            const sf::Vector2f d = vehicles[j].posPx - v.posPx;
                            const float along = Constants::dot(d, fwd);
                            const float lat = std::abs(Constants::dot(d, side));
                            if (along > 0.0f && along < 260.0f && lat < 38.0f && vehicles[j].speed < 35.0f) {
                                boxBlocked = true;
                                break;
                            }
                        }
                    }

                    if ((sig != SignalState::Green || boxBlocked) && dist > -10.0f && dist < 130.0f) {
                        mustStop = true;
                    }
                }
                break;
            }
        }

        auto checkAhead = [&](sf::Vector2f otherPos, float otherLen, float otherSpeed) {
            const sf::Vector2f d = otherPos - v.posPx;
            const float along = Constants::dot(d, fwd);
            const float lat = std::abs(Constants::dot(d, side));
            const float minSep = (v.lengthPx + otherLen) * 0.5f + 22.0f;
            const float slowGap = minSep + 70.0f;
            if (along > 0.0f && along < slowGap && lat < 38.0f) {
                if (along <= minSep) {
                    mustStop = true;
                    v.speed = 0.0f;
                } else {
                    const float t = (along - minSep) / (slowGap - minSep);
                    const float capSpeed = std::max(otherSpeed * 0.95f, v.maxSpeed * t * 0.75f);
                    desiredSpeed = std::min(desiredSpeed, capSpeed);
                }
            }
        };

        checkAhead(ambPosPx, 76.0f, 0.0f);
        for (std::size_t j = 0; j < vehicles.size(); ++j) {
            if (i == j) continue;
            checkAhead(vehicles[j].posPx, vehicles[j].lengthPx, vehicles[j].speed);
        }

        const float targetSpeed = mustStop ? 0.0f : desiredSpeed;
        const float accelRate = mustStop ? 480.0f : 180.0f;
        if (v.speed < targetSpeed)
            v.speed = std::min(targetSpeed, v.speed + accelRate * dt);
        else if (v.speed > targetSpeed)
            v.speed = std::max(targetSpeed, v.speed - accelRate * dt);

        const sf::Vector2f nextStepPos = v.posPx + fwd * (v.speed * dt);
        bool blockedByOverlap = false;
        for (std::size_t j = 0; j < vehicles.size(); ++j) {
            if (i == j) continue;
            const sf::Vector2f d = vehicles[j].posPx - nextStepPos;
            const float along = Constants::dot(d, fwd);
            const float lat = std::abs(Constants::dot(d, side));
            const float hardMin = (v.lengthPx + vehicles[j].lengthPx) * 0.5f + 16.0f;
            if (along > 0.0f && along < hardMin && lat < 36.0f) {
                blockedByOverlap = true;
                v.speed = 0.0f;
                break;
            }
        }

        const int ntx = static_cast<int>(std::floor((nextStepPos.x + fwd.x * 26.0f) / TILE_SIZE));
        const int nty = static_cast<int>(std::floor((nextStepPos.y + fwd.y * 26.0f) / TILE_SIZE));
        if (!isDrivableRoadId(tileAt(ntx, nty)) || isBlockedByCollider(nextStepPos + fwd * 22.0f, 18.0f)) {

            static constexpr std::array<std::pair<int, int>, 4> turnDirs = { { {1,0}, {-1,0}, {0,1}, {0,-1} } };
            int bestDX = -v.dirX;
            int bestDY = -v.dirY;
            for (auto [ndx, ndy] : turnDirs) {
                if (ndx == v.dirX && ndy == v.dirY) continue;
                if (ndx == -v.dirX && ndy == -v.dirY) continue;
                if (isDrivableRoadId(tileAt(tx + ndx, ty + ndy))) {
                    bestDX = ndx;
                    bestDY = ndy;
                    break;
                }
            }
            v.dirX = bestDX;
            v.dirY = bestDY;
            v.speed = std::min(v.speed, v.maxSpeed * 0.4f);
            v.posPx = { (tx + 0.5f) * TILE_SIZE, (ty + 0.5f) * TILE_SIZE };
        } else if (!blockedByOverlap) {
            v.posPx = nextStepPos;
        }

        const int curX = static_cast<int>(std::floor(v.posPx.x / TILE_SIZE));
        const int curY = static_cast<int>(std::floor(v.posPx.y / TILE_SIZE));
        const Intersection* inter = (tileAt(curX, curY) == 3) ? findIntersectionAt(curX, curY) : nullptr;

        if (inter) {
            if (inter->tileX != v.lastCrossX || inter->tileY != v.lastCrossY) {
                v.lastCrossX = inter->tileX;
                v.lastCrossY = inter->tileY;
                const unsigned int h = hashStep(static_cast<unsigned int>(
                    i * 97 + inter->tileX * 31 + inter->tileY * 17 + static_cast<int>(inter->timer * 10.0f)));
                const unsigned int roll = h % 10;
                if (roll < 2) v.plannedTurn = 1;
                else if (roll == 2) v.plannedTurn = -1;
                else v.plannedTurn = 0;
            }

            if (v.plannedTurn != 0) {
                if (v.dirX != 0) {
                    const int newDirY = (v.dirX > 0) ? v.plannedTurn : -v.plannedTurn;
                    const int targetCol = (newDirY > 0) ? inter->tileX : (inter->tileX + 1);
                    const float targetX = (targetCol + 0.5f) * TILE_SIZE;
                    const bool reached = (v.dirX > 0) ? (v.posPx.x >= targetX) : (v.posPx.x <= targetX);
                    if (reached) {
                        v.posPx.x = targetX;
                        v.dirX = 0;
                        v.dirY = newDirY;
                        v.laneTile = targetCol;
                        v.plannedTurn = 0;
                    }
                } else {
                    const int newDirX = (v.dirY > 0) ? -v.plannedTurn : v.plannedTurn;
                    const int targetRow = (newDirX < 0) ? inter->tileY : (inter->tileY + 1);
                    const float targetY = (targetRow + 0.5f) * TILE_SIZE;
                    const bool reached = (v.dirY > 0) ? (v.posPx.y >= targetY) : (v.posPx.y <= targetY);
                    if (reached) {
                        v.posPx.y = targetY;
                        v.dirY = 0;
                        v.dirX = newDirX;
                        v.laneTile = targetRow;
                        v.plannedTurn = 0;
                    }
                }
            }
        } else {
            v.plannedTurn = 0;
        }

        const float targetAngle = std::atan2(static_cast<float>(v.dirY), static_cast<float>(v.dirX));
        float diff = targetAngle - v.angle;
        while (diff > Constants::PI) diff -= 2.0f * Constants::PI;
        while (diff < -Constants::PI) diff += 2.0f * Constants::PI;
        v.angle += diff * std::min(1.0f, 12.0f * dt);

        const int curRow = std::clamp(static_cast<int>(std::floor(v.posPx.y / TILE_SIZE)), 0, mapH - 1);
        const int curCol = std::clamp(static_cast<int>(std::floor(v.posPx.x / TILE_SIZE)), 0, mapW - 1);
        if (v.posPx.x < 16.0f && v.dirX < 0) {
            if (isDrivableRoadId(tileAt(mapW - 1, curRow))) v.posPx.x = worldW - 24.0f;
            else v.dirX = 1;
        } else if (v.posPx.x > worldW - 16.0f && v.dirX > 0) {
            if (isDrivableRoadId(tileAt(0, curRow))) v.posPx.x = 24.0f;
            else v.dirX = -1;
        }
        if (v.posPx.y < 16.0f && v.dirY < 0) {
            if (isDrivableRoadId(tileAt(curCol, mapH - 1))) v.posPx.y = worldH - 24.0f;
            else v.dirY = 1;
        } else if (v.posPx.y > worldH - 16.0f && v.dirY > 0) {
            if (isDrivableRoadId(tileAt(curCol, 0))) v.posPx.y = 24.0f;
            else v.dirY = -1;
        }
    }

    for (std::size_t i = 0; i < pedestrians.size(); ++i) {
        auto& p = pedestrians[i];
        const sf::Vector2f step = sf::Vector2f(static_cast<float>(p.dirX), static_cast<float>(p.dirY)) * (p.speed * dt);
        const sf::Vector2f nextPos = p.posPx + step;
        const int ntx = static_cast<int>(std::floor(nextPos.x / TILE_SIZE));
        const int nty = static_cast<int>(std::floor(nextPos.y / TILE_SIZE));

        bool waitAtCurb = false;
        const int curId = tileAt(static_cast<int>(std::floor(p.posPx.x / TILE_SIZE)), static_cast<int>(std::floor(p.posPx.y / TILE_SIZE)));
        const int nextId = tileAt(ntx, nty);
        if (curId != 4 && nextId == 4) {
            for (const auto& inter : intersections) {
                if (std::abs(ntx - inter.tileX) <= 2 && std::abs(nty - inter.tileY) <= 2) {
                    const SignalState sig = signalForDirection(inter, p.dirX, p.dirY);
                    if (sig != SignalState::Green) {
                        waitAtCurb = true;
                    }
                    break;
                }
            }
        }

        if (waitAtCurb) {
            p.walking = false;
            continue;
        }
        p.walking = true;

        if (isWalkablePedTile(ntx, nty) && !isBlockedByCollider(nextPos, 20.0f)) {
            p.posPx = nextPos;
            p.animPhase += dt * 7.0f;

            const sf::Vector2f toPed = p.posPx - ambPosPx;
            const float d2 = Constants::dot(toPed, toPed);
            if (d2 > 1.0f && d2 < 52.0f * 52.0f) {
                const float d = std::sqrt(d2);
                const sf::Vector2f push = (toPed / d) * (70.0f * dt);
                const sf::Vector2f dodged = p.posPx + push;
                const int dtx = static_cast<int>(std::floor(dodged.x / TILE_SIZE));
                const int dty = static_cast<int>(std::floor(dodged.y / TILE_SIZE));
                if (isWalkablePedTile(dtx, dty) && !isBlockedByCollider(dodged, 20.0f))
                    p.posPx = dodged;
            }
        } else {
            pickNewPedDir(p, hashStep(static_cast<unsigned int>(i * 53 + p.animPhase * 100.0f)));
        }
    }
}

void Traffic::drawPedestrians(sf::RenderTarget& target) const
{
    const sf::View& v = target.getView();
    const sf::Vector2f vc = v.getCenter();
    const sf::Vector2f vs = v.getSize();
    const float minX = vc.x - vs.x * 0.5f - 80.0f;
    const float maxX = vc.x + vs.x * 0.5f + 80.0f;
    const float minY = vc.y - vs.y * 0.5f - 80.0f;
    const float maxY = vc.y + vs.y * 0.5f + 80.0f;

    sf::CircleShape shadow(9.0f);
    shadow.setOrigin({ 9.0f, 4.5f });
    shadow.setScale({ 1.0f, 0.45f });
    shadow.setFillColor(sf::Color(12, 14, 20, 100));

    sf::Sprite spr(npcTexture);
    for (const auto& p : pedestrians) {
        if (p.posPx.x < minX || p.posPx.x > maxX || p.posPx.y < minY || p.posPx.y > maxY)
            continue;
        const int dirIdx = (p.dirX != 0) ? 2 : ((p.dirY < 0) ? 1 : 0);
        const int step = p.walking ? (static_cast<int>(p.animPhase) % 4) : 0;
        const sf::IntRect& frame = npcWalkFrames[p.spriteIndex % npcWalkFrames.size()][dirIdx][step];
        spr.setTextureRect(frame);
        spr.setOrigin({ frame.size.x * 0.5f, static_cast<float>(frame.size.y) });

        const float flipX = (p.dirX < 0) ? -2.0f : 2.0f;
        spr.setScale({ flipX, 2.0f });

        const float px = std::floor(p.posPx.x);
        const float py = std::floor(p.posPx.y);
        shadow.setPosition({ px, py - 1.0f });
        target.draw(shadow);

        spr.setPosition({ px, py });
        target.draw(spr);
    }
}

void Traffic::drawVehicles(sf::RenderTarget& target) const
{
    const sf::View& vView = target.getView();
    const sf::Vector2f vc = vView.getCenter();
    const sf::Vector2f vs = vView.getSize();
    const float minX = vc.x - vs.x * 0.5f - 140.0f;
    const float maxX = vc.x + vs.x * 0.5f + 140.0f;
    const float minY = vc.y - vs.y * 0.5f - 140.0f;
    const float maxY = vc.y + vs.y * 0.5f + 140.0f;

    for (const auto& v : vehicles) {
        if (v.posPx.x < minX || v.posPx.x > maxX || v.posPx.y < minY || v.posPx.y > maxY)
            continue;
        const sf::Texture& tex = vehicleTextures[v.texIndex];
        sf::Sprite spr(tex);
        const sf::FloatRect bounds = spr.getLocalBounds();
        spr.setOrigin({ bounds.size.x * 0.5f, bounds.size.y * 0.5f });

        const float scale = v.lengthPx / bounds.size.y;
        spr.setScale({ scale, scale });
        spr.setRotation(sf::radians(v.angle) - sf::degrees(90.0f));

        const sf::Vector2f rightVec(-std::sin(v.angle), std::cos(v.angle));
        const sf::Vector2f drawPos = v.posPx + rightVec * v.laneOffsetPx;

        sf::Sprite sh = spr;
        sh.setColor(sf::Color(10, 12, 18, 85));
        sh.setPosition({ drawPos.x + 5.0f, drawPos.y + 6.0f });
        target.draw(sh);

        if (v.brakingHard)
            spr.setColor(sf::Color(255, 200, 195));
        spr.setPosition(drawPos);
        target.draw(spr);
    }
}

void Traffic::drawSignals(sf::RenderTarget& target) const
{
    const sf::View& vView = target.getView();
    const sf::Vector2f vc = vView.getCenter();
    const sf::Vector2f vs = vView.getSize();
    const float minX = vc.x - vs.x * 0.5f - 220.0f;
    const float maxX = vc.x + vs.x * 0.5f + 220.0f;
    const float minY = vc.y - vs.y * 0.5f - 220.0f;
    const float maxY = vc.y + vs.y * 0.5f + 220.0f;

    sf::CircleShape glow(7.0f);
    glow.setOrigin({ 7.0f, 7.0f });

    sf::RectangleShape barEW({ 28.0f, 5.0f });
    barEW.setOrigin({ 14.0f, 2.5f });
    barEW.setOutlineThickness(1.0f);
    barEW.setOutlineColor(sf::Color(18, 20, 26));

    sf::RectangleShape barNS({ 5.0f, 28.0f });
    barNS.setOrigin({ 2.5f, 14.0f });
    barNS.setOutlineThickness(1.0f);
    barNS.setOutlineColor(sf::Color(18, 20, 26));

    for (const auto& inter : intersections) {
        const float ix = inter.tileX * TILE_SIZE;
        const float iy = inter.tileY * TILE_SIZE;
        if (ix < minX || ix > maxX || iy < minY || iy > maxY)
            continue;
        const sf::Color ewCol = signalColor(inter.getEW());
        const sf::Color nsCol = signalColor(inter.getNS());

        const float postX = (inter.tileX - 1 + 0.5f) * TILE_SIZE;
        const float postY = (inter.tileY - 1 + 0.35f) * TILE_SIZE;
        glow.setFillColor(sf::Color(ewCol.r, ewCol.g, ewCol.b, 95));
        glow.setPosition({ postX, postY });
        target.draw(glow);

        barEW.setFillColor(ewCol);
        barEW.setPosition({ (inter.tileX - 0.1f) * TILE_SIZE, (inter.tileY + 1.0f) * TILE_SIZE });
        target.draw(barEW);

        barNS.setFillColor(nsCol);
        barNS.setPosition({ (inter.tileX + 1.0f) * TILE_SIZE, (inter.tileY - 0.1f) * TILE_SIZE });
        target.draw(barNS);
    }
}

std::vector<sf::FloatRect> Traffic::getVehicleColliders() const
{
    std::vector<sf::FloatRect> out;
    out.reserve(vehicles.size());
    for (const auto& v : vehicles) {
        const bool horiz = (v.dirX != 0);
        const float w = horiz ? v.lengthPx * 0.85f : v.widthPx * 0.85f;
        const float h = horiz ? v.widthPx * 0.85f : v.lengthPx * 0.85f;
        const sf::Vector2f rightVec(-std::sin(v.angle), std::cos(v.angle));
        const sf::Vector2f p = v.posPx + rightVec * v.laneOffsetPx;
        out.push_back(sf::FloatRect({ p.x - w * 0.5f, p.y - h * 0.5f }, { w, h }));
    }
    return out;
}

int Traffic::collectNearMisses(sf::Vector2f ambPosPx, float ambSpeedMps)
{
    if (ambSpeedMps < 14.0f) return 0;
    int hits = 0;
    for (auto& v : vehicles) {
        if (v.nearMissCooldown > 0.0f) continue;
        const float dx = v.posPx.x - ambPosPx.x;
        const float dy = v.posPx.y - ambPosPx.y;
        const float d2 = dx * dx + dy * dy;
        if (d2 < 82.0f * 82.0f && d2 > 30.0f * 30.0f) {
            v.nearMissCooldown = 2.5f;
            ++hits;
        }
    }
    return hits;
}

sf::Vector2f Traffic::pickPickupSpot(unsigned int runSeed, const std::vector<sf::Vector2f>& avoidPositions) const
{
    std::vector<sf::Vector2f> candidates;
    for (int y : horizBoulevards) {
        for (int x = 4; x < mapW - 4; x += 6) {
            const int id = tileAt(x, y + 1);
            if (id == 1 || id == 2 || id == 4) {
                sf::Vector2f p((x + 0.5f) * TILE_SIZE, (y + 1.5f) * TILE_SIZE);
                bool tooClose = false;
                for (const sf::Vector2f& av : avoidPositions) {
                    const float dx = p.x - av.x;
                    const float dy = p.y - av.y;
                    if (dx * dx + dy * dy <= 750.0f * 750.0f) {
                        tooClose = true;
                        break;
                    }
                }
                if (!tooClose)
                    candidates.push_back(p);
            }
        }
    }
    if (candidates.empty())
        return { 46.0f * TILE_SIZE, 33.5f * TILE_SIZE };
    const unsigned int h = hashStep(runSeed * 2654435761u + 17u);
    return candidates[h % candidates.size()];
}

sf::Vector2f Traffic::stepRivalOnRoads(sf::Vector2f posPx, sf::Vector2f targetPx, float speedPx, float dt, int& dirX, int& dirY, float& angleRad, sf::Vector2f playerPosPx, bool* outCrashed, bool* outDrifting) const
{
    auto isRoad = [&](int x, int y) {
        const int id = tileAt(x, y);
        return id == 1 || id == 2 || id == 3 || id == 4;
    };
    auto isPassable = [&](int x, int y) {
        const int id = tileAt(x, y);
        if (id == 1 || id == 2 || id == 3 || id == 4)
            return true;
        if (id == 0 || id == 6 || id == 8) {
            const sf::Vector2f c((x + 0.5f) * TILE_SIZE, (y + 0.5f) * TILE_SIZE);
            return !isBlockedByCollider(c, 22.0f);
        }
        return false;
    };

    const int tx = std::clamp(static_cast<int>(std::floor(posPx.x / TILE_SIZE)), 0, mapW - 1);
    const int ty = std::clamp(static_cast<int>(std::floor(posPx.y / TILE_SIZE)), 0, mapH - 1);
    const float centerX = (tx + 0.5f) * TILE_SIZE;
    const float centerY = (ty + 0.5f) * TILE_SIZE;

    const bool nearCenter = (std::abs(posPx.x - centerX) < 34.0f && std::abs(posPx.y - centerY) < 34.0f);

    if (nearCenter || !isPassable(tx + dirX, ty + dirY)) {
        static constexpr std::array<std::pair<int, int>, 4> dirs = { { {1,0}, {-1,0}, {0,1}, {0,-1} } };

        int gx = std::clamp(static_cast<int>(std::floor(targetPx.x / TILE_SIZE)), 0, mapW - 1);
        int gy = std::clamp(static_cast<int>(std::floor(targetPx.y / TILE_SIZE)), 0, mapH - 1);
        if (!isPassable(gx, gy)) {
            float bestSnap = 1e18f;
            int snapX = gx, snapY = gy;
            for (int ry = std::max(0, gy - 3); ry <= std::min(mapH - 1, gy + 3); ++ry) {
                for (int rx = std::max(0, gx - 3); rx <= std::min(mapW - 1, gx + 3); ++rx) {
                    if (!isPassable(rx, ry)) continue;
                    const float d = std::hypot((rx + 0.5f) * TILE_SIZE - targetPx.x, (ry + 0.5f) * TILE_SIZE - targetPx.y);
                    if (d < bestSnap) {
                        bestSnap = d;
                        snapX = rx;
                        snapY = ry;
                    }
                }
            }
            gx = snapX;
            gy = snapY;
        }

        if (gx != lastBfsGx || gy != lastBfsGy || rivalBfsDist.size() != static_cast<std::size_t>(mapW * mapH)) {
            rivalBfsDist.assign(static_cast<std::size_t>(mapW * mapH), -1);
            if (isPassable(gx, gy)) {
                std::queue<std::pair<int, int>> q;
                rivalBfsDist[static_cast<std::size_t>(gy * mapW + gx)] = 0;
                q.push({ gx, gy });
                while (!q.empty()) {
                    auto [cx, cy] = q.front();
                    q.pop();
                    const int cd = rivalBfsDist[static_cast<std::size_t>(cy * mapW + cx)];
                    for (auto [ndx, ndy] : dirs) {
                        const int nx = cx + ndx;
                        const int ny = cy + ndy;
                        if (nx < 0 || nx >= mapW || ny < 0 || ny >= mapH) continue;
                        const std::size_t nIdx = static_cast<std::size_t>(ny * mapW + nx);
                        if (rivalBfsDist[nIdx] != -1 || !isPassable(nx, ny)) continue;
                        rivalBfsDist[nIdx] = cd + (isRoad(nx, ny) ? 1 : 2);
                        q.push({ nx, ny });
                    }
                }
            }
            lastBfsGx = gx;
            lastBfsGy = gy;
        }

        float bestScore = 1e18f;
        int bestDX = dirX;
        int bestDY = dirY;
        bool found = false;

        for (auto [ndx, ndy] : dirs) {
            const int nx = tx + ndx;
            const int ny = ty + ndy;
            if (!isPassable(nx, ny)) continue;
            const bool isUTurn = (ndx == -dirX && ndy == -dirY);
            const int bfsD = (nx >= 0 && nx < mapW && ny >= 0 && ny < mapH)
                ? rivalBfsDist[static_cast<std::size_t>(ny * mapW + nx)]
                : -1;
            float score = 0.0f;
            if (bfsD >= 0) {
                score = static_cast<float>(bfsD) * 100.0f + (isUTurn ? 180.0f : 0.0f);
            } else {
                const sf::Vector2f nextCenter((nx + 0.5f) * TILE_SIZE, (ny + 0.5f) * TILE_SIZE);
                score = 100000.0f + std::hypot(targetPx.x - nextCenter.x, targetPx.y - nextCenter.y) + (isUTurn ? 600.0f : 0.0f);
            }
            if (score < bestScore) {
                bestScore = score;
                bestDX = ndx;
                bestDY = ndy;
                found = true;
            }
        }
        if (found && (bestDX != dirX || bestDY != dirY)) {
            dirX = bestDX;
            dirY = bestDY;
        }
    }

    float effectiveSpeed = speedPx * 1.12f;
    const sf::Vector2f fwd(static_cast<float>(dirX), static_cast<float>(dirY));
    const sf::Vector2f side(-fwd.y, fwd.x);
    float chaoticWeave = std::sin((posPx.x + posPx.y) * 0.014f) * 105.0f;
    float overtakeShift = 0.0f;
    bool swerving = false;

    for (const auto& v : vehicles) {
        const sf::Vector2f d = v.posPx - posPx;
        const float along = Constants::dot(d, fwd);
        const float lat = Constants::dot(d, side);
        if (along > -15.0f && along < 175.0f && std::abs(lat) < 52.0f) {
            const int sSign = (lat >= 0.0f) ? -1 : 1;
            overtakeShift = static_cast<float>(sSign) * 310.0f;
            effectiveSpeed = speedPx * 1.22f;
            swerving = true;
            break;
        }
    }

    const sf::Vector2f moveDelta = (fwd * effectiveSpeed + side * (overtakeShift + chaoticWeave)) * dt;
    posPx += moveDelta;

    constexpr float rivalRadiusPx = 22.0f;
    bool crashed = false;
    auto resolveRects = [&](const std::vector<sf::FloatRect>& rects) {
        for (const sf::FloatRect& r : rects) {
            const float cx = std::clamp(posPx.x, r.position.x, r.position.x + r.size.x);
            const float cy = std::clamp(posPx.y, r.position.y, r.position.y + r.size.y);
            const float dx = posPx.x - cx;
            const float dy = posPx.y - cy;
            const float d2 = dx * dx + dy * dy;
            if (d2 < rivalRadiusPx * rivalRadiusPx && d2 > 1e-6f) {
                const float dist = std::sqrt(d2);
                const float pen = rivalRadiusPx - dist;
                posPx += sf::Vector2f(dx / dist, dy / dist) * pen;
                if (pen > 1.5f)
                    crashed = true;
            }
        }
    };
    resolveRects(colliders);
    resolveRects(getVehicleColliders());

    {
        const float dx = posPx.x - playerPosPx.x;
        const float dy = posPx.y - playerPosPx.y;
        const float d2 = dx * dx + dy * dy;
        constexpr float minSep = rivalRadiusPx + 24.0f;
        if (d2 < minSep * minSep && d2 > 1e-6f) {
            const float dist = std::sqrt(d2);
            const float pen = minSep - dist;
            posPx += sf::Vector2f(dx / dist, dy / dist) * pen;
            if (pen > 1.5f)
                crashed = true;
        }
    }

    if (outCrashed)
        *outCrashed = crashed;

    posPx.x = std::clamp(posPx.x, rivalRadiusPx, mapW * TILE_SIZE - rivalRadiusPx);
    posPx.y = std::clamp(posPx.y, rivalRadiusPx, mapH * TILE_SIZE - rivalRadiusPx);

    const float moveAngle = (Constants::dot(moveDelta, moveDelta) > 1e-4f)
        ? std::atan2(moveDelta.y, moveDelta.x)
        : std::atan2(static_cast<float>(dirY), static_cast<float>(dirX));
    float diff = moveAngle - angleRad;
    while (diff > Constants::PI) diff -= 2.0f * Constants::PI;
    while (diff < -Constants::PI) diff += 2.0f * Constants::PI;

    const bool drifting = swerving || std::abs(diff) > 0.22f || !isRoad(tx, ty);
    if (outDrifting)
        *outDrifting = drifting;

    const float driftSlip = drifting ? ((diff >= 0.0f ? 1.0f : -1.0f) * 0.35f) : 0.0f;
    angleRad += (diff + driftSlip) * std::min(1.0f, 9.0f * dt);
    return posPx;
}
