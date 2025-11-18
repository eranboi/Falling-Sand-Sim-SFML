#include "Steam.hpp"
#include "Utils.hpp"

sf::Color Steam::getColor() const {
    sf::Color coldColor = sf::Color(180, 180, 180);
    sf::Color hotColor = sf::Color(255, 200, 150);

    float t = (getTemperature() - 20.0f) / (100.0f - 20.0f);
    t = std::clamp(t, 0.0f, 1.0f);

    return Utils::lerpColor(coldColor, hotColor, t);
}