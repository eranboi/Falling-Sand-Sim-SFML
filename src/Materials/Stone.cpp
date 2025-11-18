#include "Stone.hpp"
#include "Utils.hpp"

sf::Color Stone::getColor() const {
    sf::Color coldColor = sf::Color(60, 60, 60);    // Koyu gri
    sf::Color hotColor = sf::Color(180, 80, 40);     // Kýzarmýþ taþ

    float t = (getTemperature() - 20.0f) / (800.0f - 20.0f);
    t = std::clamp(t, 0.0f, 1.0f);

    return Utils::lerpColor(coldColor, hotColor, t);
}