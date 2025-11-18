#include "Sand.hpp"
#include "Water.hpp"
#include "Simulation.hpp"
#include "Utils.hpp"

sf::Color Sand::getColor() const {
    sf::Color coldColor = sf::Color(194, 178, 128);
    sf::Color hotColor = sf::Color(255, 100, 50);

    // Temp 20 ile 100 derece arasýnda lineer map
    float t = (getTemperature() - 20.0f) / (100.0f - 20.0f);
    t = std::clamp(t, 0.0f, 1.0f);

    return Utils::lerpColor(coldColor, hotColor, t);
    
}