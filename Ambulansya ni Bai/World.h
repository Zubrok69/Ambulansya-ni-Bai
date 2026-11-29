#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>
#include <vector>

class World {
public:
    bool init();
    void update(float dt, sf::Vector2f ambPosPx);
    void draw(sf::RenderTarget& target, float ambY) const;
    void drawOverlay(sf::RenderTarget& target, float ambY) const;

    const std::vector<sf::FloatRect>& getColliders() const { return colliders; }
    sf::FloatRect getBounds() const { return worldBounds; }
    sf::Vector2f getAmbStartMeters() const { return ambStartMeters; }
    sf::Vector2f getHospitalErPosPx() const { return hospitalErPosPx; }
    const sf::Texture& getMinimapTexture() const { return minimapTexture; }

private:
    struct BuildingVisual {
        sf::FloatRect visualBounds;
        float sortY = 0.0f;
        float alpha = 255.0f;
        sf::VertexArray va{ sf::PrimitiveType::Triangles };
        sf::VertexArray rooftopVA{ sf::PrimitiveType::Triangles };
    };

    void appendQuad(sf::VertexArray& va, sf::FloatRect dest, sf::IntRect src, bool rotate90 = false) const;
    sf::IntRect getUrbanFrame(const std::string& name) const;
    sf::IntRect getExtraFrame(const std::string& name) const;
    sf::IntRect getPropsPlusFrame(const std::string& name) const;
    sf::IntRect getParkFrame(const std::string& name) const;
    sf::IntRect getVendorFrame(const std::string& name) const;

    sf::Texture urbanTexture;
    sf::Texture extraTexture;
    sf::Texture propsPlusTexture;
    sf::Texture parkTexture;
    sf::Texture vendorsTexture;
    sf::Texture minimapTexture;
    std::unordered_map<std::string, sf::IntRect> urbanFrames;
    std::unordered_map<std::string, sf::IntRect> extraFrames;
    std::unordered_map<std::string, sf::IntRect> propsPlusFrames;
    std::unordered_map<std::string, sf::IntRect> parkFrames;
    std::unordered_map<std::string, sf::IntRect> vendorsFrames;

    sf::VertexArray groundVA{ sf::PrimitiveType::Triangles };
    sf::VertexArray parkVA{ sf::PrimitiveType::Triangles };
    std::vector<BuildingVisual> buildings;
    sf::VertexArray shadowVA{ sf::PrimitiveType::Triangles };
    sf::VertexArray structuresVA{ sf::PrimitiveType::Triangles };
    sf::VertexArray propsPlusVA{ sf::PrimitiveType::Triangles };
    sf::VertexArray vendorsVA{ sf::PrimitiveType::Triangles };
    sf::VertexArray extrasVA{ sf::PrimitiveType::Triangles };
    sf::VertexArray overlayVA{ sf::PrimitiveType::Triangles };

    sf::FloatRect worldBounds;
    std::vector<sf::FloatRect> colliders;
    sf::Vector2f ambStartMeters;
    sf::Vector2f hospitalErPosPx;
};
