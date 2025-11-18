#include "Lava.hpp"
#include "Utils.hpp"
#include "Simulation.hpp"
#include "Stone.hpp"

// Lava.cpp
sf::Color Lava::getColor() const {
    sf::Color coldColor = sf::Color(150, 50, 0);
    sf::Color hotColor = sf::Color(255, 200, 50);

    float t = (getTemperature() - 500.0f) / (1200.0f - 500.0f);
    t = std::clamp(t, 0.0f, 1.0f);

    return Utils::lerpColor(coldColor, hotColor, t);
}

void Lava::interact(int x, int y, Simulation& sim) {
    this->Liquid::interact(x, y, sim);

    if (getTemperature() <= 500) {
        // Turn to stone
        sim.getGrid().setCell(x, y, new Stone());
    }
}