#pragma once
#include <SFML/Graphics.hpp>
#include <stdint.h>
#include <algorithm>

namespace Utils {
    inline sf::Color lerpColor(const sf::Color& start, const sf::Color& end, float t) {
        t = std::clamp(t, 0.0f, 1.0f);
        int r = static_cast<int>(start.r + t * (end.r - start.r));
        int g = static_cast<int>(start.g + t * (end.g - start.g));
        int b = static_cast<int>(start.b + t * (end.b - start.b));
        int a = static_cast<int>(start.a + t * (end.a - start.a));
        return sf::Color(r, g, b, a);
    }
}
