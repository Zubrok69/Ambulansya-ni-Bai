#include "TireEffects.h"
#include "Constants.h"

#include <algorithm>
#include <cmath>
#include <cstdint>

TireEffects::TireEffects()
    : skidVA(sf::PrimitiveType::Triangles)
    , puff(1.0f)
    , rng(12345)
    , rnd(-1.0f, 1.0f)
{
    puff.setOrigin({ 1.0f, 1.0f });
}

void TireEffects::update(float dt, bool skidding, sf::Vector2f wheelLeft, sf::Vector2f wheelRight)
{
    if (skidding)
    {
        if (wasSkidding)
        {
            skids.push_back({ lastL, wheelLeft, Constants::SKID_LIFE });
            skids.push_back({ lastR, wheelRight, Constants::SKID_LIFE });
        }
        lastL = wheelLeft;
        lastR = wheelRight;

        smokeTimer += dt;
        while (smokeTimer > 0.02f)
        {
            smokeTimer -= 0.02f;
            for (const sf::Vector2f& w : { wheelLeft, wheelRight })
            {
                Smoke s;
                s.pos = w;
                s.vel = { rnd(rng) * 15.0f, rnd(rng) * 15.0f };
                s.maxLife = 0.6f + 0.4f * (rnd(rng) * 0.5f + 0.5f);
                s.life = s.maxLife;
                s.size = 3.0f;
                smokes.push_back(s);
            }
        }
    }
    wasSkidding = skidding;

    for (SkidSegment& s : skids)
        s.life -= dt;
    skids.erase(
        std::remove_if(skids.begin(), skids.end(), [](const SkidSegment& s) { return s.life <= 0.0f; }),
        skids.end()
    );
    if (skids.size() > Constants::MAX_SKID_SEGMENTS)
        skids.erase(skids.begin(), skids.begin() + (skids.size() - Constants::MAX_SKID_SEGMENTS));

    for (Smoke& s : smokes)
    {
        s.life -= dt;
        s.pos += s.vel * dt;
        s.vel *= 0.96f;
        s.size += 18.0f * dt;
    }
    smokes.erase(
        std::remove_if(smokes.begin(), smokes.end(), [](const Smoke& s) { return s.life <= 0.0f; }),
        smokes.end()
    );

    skidVA.clear();
    for (const SkidSegment& s : skids)
    {
        sf::Vector2f d = s.b - s.a;
        float len = std::sqrt(d.x * d.x + d.y * d.y);
        if (len < 0.01f)
            continue;

        sf::Vector2f n(-d.y / len * Constants::SKID_WIDTH * 0.5f, d.x / len * Constants::SKID_WIDTH * 0.5f);
        auto alpha = static_cast<std::uint8_t>(150.0f * std::min(1.0f, s.life / (Constants::SKID_LIFE * 0.5f)));
        sf::Color col(15, 15, 15, alpha);

        skidVA.append(sf::Vertex(s.a + n, col));
        skidVA.append(sf::Vertex(s.a - n, col));
        skidVA.append(sf::Vertex(s.b + n, col));
        skidVA.append(sf::Vertex(s.b + n, col));
        skidVA.append(sf::Vertex(s.a - n, col));
        skidVA.append(sf::Vertex(s.b - n, col));
    }
}

void TireEffects::drawSkids(sf::RenderTarget& target) const
{
    target.draw(skidVA);
}

void TireEffects::drawSmoke(sf::RenderTarget& target) const
{
    for (const Smoke& s : smokes)
    {
        float t = s.life / s.maxLife;
        puff.setScale({ s.size, s.size });
        puff.setPosition(s.pos);
        puff.setFillColor(sf::Color(210, 210, 210, static_cast<std::uint8_t>(110.0f * t)));
        target.draw(puff);
    }
}
