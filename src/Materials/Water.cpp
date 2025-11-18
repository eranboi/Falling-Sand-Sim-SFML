#include "Water.hpp"
#include "Simulation.hpp"
#include "Utils.hpp"
#include "Steam.hpp"

sf::Color Water::getColor() const {
    sf::Color coldColor = sf::Color(50, 150, 255);
    sf::Color hotColor = sf::Color(255, 100, 100);

    float t = (getTemperature() - 20.0f) / (100.0f - 20.0f);
    t = std::clamp(t, 0.0f, 1.0f);

    return Utils::lerpColor(coldColor, hotColor, t);
}

void Water::interact(int x, int y, Simulation& sim) {
    this->Liquid::interact(x, y, sim);

    if (getTemperature() >= 100) {
        // Turn to steam
        sim.getGrid().setCell(x, y, new Steam());
    }
}