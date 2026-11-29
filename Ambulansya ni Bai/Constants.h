#pragma once

#include <SFML/System/Vector2.hpp>

namespace Constants {
    inline constexpr float WIN_W = 1280.0f;
    inline constexpr float WIN_H = 720.0f;

    inline constexpr float PIXELS_PER_METER = 20.0f;
    inline constexpr float FIXED_DT = 1.0f / 60.0f;
    inline constexpr float MAX_FRAME_TIME = 0.25f;

    inline constexpr float SKID_LIFE = 8.0f;
    inline constexpr float SKID_WIDTH = 3.0f;
    inline constexpr std::size_t MAX_SKID_SEGMENTS = 6000;

    inline constexpr float PI = 3.14159265f;

    inline float dot(sf::Vector2f a, sf::Vector2f b) {
        return a.x * b.x + a.y * b.y;
    }
}
