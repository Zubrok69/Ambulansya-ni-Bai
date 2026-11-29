#include "Amb.h"
#include "Constants.h"

#include <SFML/Window/Keyboard.hpp>
#include <algorithm>
#include <cmath>

Amb::Amb(const sf::Texture& texture, sf::Vector2f startPosMeters, float startAngle)
    : pos(startPosMeters)
    , angle(startAngle)
    , sprite(texture)
{
    sf::FloatRect bounds = sprite.getLocalBounds();
    sprite.setOrigin({ bounds.size.x / 2.0f, bounds.size.y / 2.0f });

    constexpr float targetLengthMeters = 3.8f;
    const float scale = (targetLengthMeters * Constants::PIXELS_PER_METER) / bounds.size.y;
    sprite.setScale({ scale, scale });

    sprite.setPosition(getPositionPixels());
    sprite.setRotation(sf::radians(angle) + sf::degrees(90.0f));
}

void Amb::setSirenAssets(const sf::Texture* tex, const std::array<sf::IntRect, 5>& frames)
{
    sirenTexture = tex;
    sirenFrames = frames;
}

void Amb::setTurboAssets(const sf::Texture* tex, const std::array<sf::IntRect, 4>& frames)
{
    turboTexture = tex;
    turboFrames = frames;
}

void Amb::handleInput()
{
    throttle = 0.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) throttle += 1.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) throttle -= 1.0f;
    handbrake = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space);

    steerTarget = 0.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) steerTarget -= 1.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) steerTarget += 1.0f;

    boostPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift)
        || sf::Keyboard::isKeyPressed(sf::Keyboard::Key::RShift);
}

void Amb::addBoost(float amount)
{
    boostMeter = std::clamp(boostMeter + amount, 0.0f, 100.0f);
}

void Amb::update(float dt)
{
    if (boostPressed && !limpMode && boostTimer <= 0.0f && boostMeter >= 25.0f) {
        boostMeter -= 25.0f;
        boostTimer = 1.5f;
    }
    if (boostTimer > 0.0f) {
        boostTimer = std::max(0.0f, boostTimer - dt);
        boostAnimTimer += dt;
        if (limpMode) boostTimer = 0.0f;
    }

    const float engineForce = limpMode ? 3600.0f : (boostTimer > 0.0f ? 9200.0f : 6000.0f);
    constexpr float brakeForce = 8000.0f;
    const float drag = (boostTimer > 0.0f) ? 0.85f : 1.2f;
    constexpr float rollingRes = 150.0f;
    constexpr float mass = 1000.0f;
    constexpr float maxSteer = 0.6f;
    constexpr float wheelBase = 2.5f;

    steer += (steerTarget - steer) * std::min(1.0f, 8.0f * dt);

    const float grip = handbrake ? 0.15f : 1.0f;

    sf::Vector2f forward(std::cos(angle), std::sin(angle));
    sf::Vector2f right(-forward.y, forward.x);

    float vForward = Constants::dot(vel, forward);

    float force = throttle * engineForce;
    if (throttle < 0.0f && vForward > 0.5f)
        force = throttle * brakeForce;
    else if (throttle < 0.0f)
        force *= 0.5f;

    float speed = std::sqrt(Constants::dot(vel, vel));
    sf::Vector2f resist = vel * (-(drag * speed + rollingRes));
    if (throttle == 0.0f)
        resist = resist * 3.0f;

    sf::Vector2f accel = (forward * force + resist) / mass;
    vel += accel * dt;

    float vSide = Constants::dot(vel, right);

    slip = std::abs(vSide);
    skidding = slip > 2.5f || (throttle < 0.0f && vForward > 10.0f);

    vel -= right * (vSide * grip);

    vForward = Constants::dot(vel, forward);
    speed = std::sqrt(Constants::dot(vel, vel));
    float steerAngle = steer * maxSteer / (1.0f + speed * 0.04f);
    angularVel = (vForward / wheelBase) * std::tan(steerAngle);
    angle += angularVel * dt;

    if (throttle == 0.0f && speed < 0.05f)
        vel = { 0.0f, 0.0f };

    pos += vel * dt;
    if (sirenEnabled)
        sirenTimer += dt;

    sprite.setPosition(getPositionPixels());
    sprite.setRotation(sf::radians(angle) + sf::degrees(90.0f));
}

float Amb::resolveCollision(const std::vector<sf::FloatRect>& obstacles, sf::FloatRect worldBounds)
{
    constexpr float radiusPx = 24.0f;
    sf::Vector2f p = getPositionPixels();
    float maxImpactMps = 0.0f;

    if (p.x - radiusPx < worldBounds.position.x) {
        p.x = worldBounds.position.x + radiusPx;
        maxImpactMps = std::max(maxImpactMps, std::abs(vel.x));
        vel.x = std::max(0.0f, -vel.x * 0.3f);
    } else if (p.x + radiusPx > worldBounds.position.x + worldBounds.size.x) {
        p.x = worldBounds.position.x + worldBounds.size.x - radiusPx;
        maxImpactMps = std::max(maxImpactMps, std::abs(vel.x));
        vel.x = std::min(0.0f, -vel.x * 0.3f);
    }

    if (p.y - radiusPx < worldBounds.position.y) {
        p.y = worldBounds.position.y + radiusPx;
        maxImpactMps = std::max(maxImpactMps, std::abs(vel.y));
        vel.y = std::max(0.0f, -vel.y * 0.3f);
    } else if (p.y + radiusPx > worldBounds.position.y + worldBounds.size.y) {
        p.y = worldBounds.position.y + worldBounds.size.y - radiusPx;
        maxImpactMps = std::max(maxImpactMps, std::abs(vel.y));
        vel.y = std::min(0.0f, -vel.y * 0.3f);
    }

    for (const sf::FloatRect& r : obstacles) {
        const float closestX = std::clamp(p.x, r.position.x, r.position.x + r.size.x);
        const float closestY = std::clamp(p.y, r.position.y, r.position.y + r.size.y);
        const float dx = p.x - closestX;
        const float dy = p.y - closestY;
        const float distSq = dx * dx + dy * dy;

        if (distSq < radiusPx * radiusPx && distSq > 1e-6f) {
            const float dist = std::sqrt(distSq);
            const sf::Vector2f n(dx / dist, dy / dist);
            p += n * (radiusPx - dist);

            const float vn = Constants::dot(vel, n);
            if (vn < 0.0f) {
                maxImpactMps = std::max(maxImpactMps, -vn);
                vel -= n * (vn * 1.25f);
                vel *= 0.85f;
            }
        }
    }

    pos = p / Constants::PIXELS_PER_METER;
    sprite.setPosition(p);
    return maxImpactMps;
}

void Amb::draw(sf::RenderTarget& target) const
{
    if (boostTimer > 0.0f) {
        const sf::Vector2f f(std::cos(angle), std::sin(angle));
        const sf::Vector2f exhaustPos = getPositionPixels() - f * 35.0f;
        sf::RenderStates addStates;
        addStates.blendMode = sf::BlendAdd;
        if (turboTexture) {
            const std::size_t frameIdx = static_cast<std::size_t>(boostAnimTimer * 16.0f) % turboFrames.size();
            const sf::IntRect& fr = turboFrames[frameIdx];
            sf::Sprite flameSpr(*turboTexture, fr);
            flameSpr.setOrigin({ fr.size.x * 0.5f, 2.0f });
            const float pulse = 1.85f + 0.15f * std::sin(boostAnimTimer * 40.0f);
            flameSpr.setScale({ 1.8f, pulse });
            flameSpr.setRotation(sf::radians(angle) + sf::degrees(90.0f));
            flameSpr.setPosition(exhaustPos);
            target.draw(flameSpr);
            flameSpr.setColor(sf::Color(180, 240, 255, 160));
            target.draw(flameSpr, addStates);
        } else {
            sf::CircleShape flame(16.0f);
            flame.setOrigin({ 16.0f, 16.0f });
            flame.setScale({ 1.4f, 0.85f });
            flame.setRotation(sf::radians(angle));
            flame.setPosition(exhaustPos);
            flame.setFillColor(sf::Color(55, 210, 255, 165));
            target.draw(flame, addStates);
        }
    }

    target.draw(sprite);

    if (sirenEnabled && sirenTexture) {
        const sf::Vector2f f(std::cos(angle), std::sin(angle));
        const sf::Vector2f r(-f.y, f.x);
        const sf::Vector2f barPos = getPositionPixels() + f * 6.0f;
        const sf::Angle rot = sf::radians(angle) + sf::degrees(90.0f);

        const float phase = std::fmod(sirenTimer * 3.5f, 1.0f);
        const bool redPhase = (phase < 0.5f);
        const float pulse = std::abs(std::sin(sirenTimer * 22.0f));
        const std::uint8_t redAlpha = redPhase ? static_cast<std::uint8_t>(110 + 115 * pulse) : 25;
        const std::uint8_t blueAlpha = !redPhase ? static_cast<std::uint8_t>(110 + 115 * pulse) : 25;

        const sf::IntRect& barRect = redPhase ? sirenFrames[2] : sirenFrames[3];
        sf::Sprite bar(*sirenTexture, barRect);
        bar.setOrigin({ barRect.size.x * 0.5f, barRect.size.y * 0.5f });
        bar.setScale({ 1.45f, 1.45f });
        bar.setRotation(rot);
        bar.setPosition(barPos);
        target.draw(bar);

        sf::RenderStates addStates;
        addStates.blendMode = sf::BlendAdd;

        sf::Sprite redGlow(*sirenTexture, sirenFrames[0]);
        redGlow.setOrigin({ sirenFrames[0].size.x * 0.5f, sirenFrames[0].size.y * 0.5f });
        redGlow.setScale({ 2.6f, 2.6f });
        redGlow.setColor(sf::Color(255, 255, 255, redAlpha));
        redGlow.setPosition(barPos - r * 10.0f);
        target.draw(redGlow, addStates);

        sf::Sprite blueGlow(*sirenTexture, sirenFrames[1]);
        blueGlow.setOrigin({ sirenFrames[1].size.x * 0.5f, sirenFrames[1].size.y * 0.5f });
        blueGlow.setScale({ 2.6f, 2.6f });
        blueGlow.setColor(sf::Color(255, 255, 255, blueAlpha));
        blueGlow.setPosition(barPos + r * 10.0f);
        target.draw(blueGlow, addStates);
    }
}

sf::Vector2f Amb::wheelPos(float back, float side) const
{
    sf::Vector2f f(std::cos(angle), std::sin(angle));
    sf::Vector2f r(-f.y, f.x);
    return (pos - f * back + r * side) * Constants::PIXELS_PER_METER;
}

sf::Vector2f Amb::getPositionPixels() const
{
    return pos * Constants::PIXELS_PER_METER;
}
