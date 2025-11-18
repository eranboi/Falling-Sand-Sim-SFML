#include "Gas.hpp"
#include "Simulation.hpp"
#include "Utils.hpp"

void Gas::update(int x, int y, Simulation& sim){
    Grid& grid = sim.getGrid();
    int width = sim.getWidth();
    int height = sim.getHeight();

    int aboveY = y - 1;
    int leftX = x - 1;
    int rightX = x + 1;

    Material* above = (aboveY >= 0) ? grid.getCell(x, aboveY) : nullptr;

    // Check if the above cell is empty
    if (above == nullptr) {
        grid.swap(x, y, x, aboveY);
    }
    // Check for high density and non-solid materials.
    else if (!above->isSolid() && above->getDensity() > this->getDensity()) {
        grid.swap(x, y, x, aboveY);
    }
    // Down-left
    else if (aboveY >= 0 && leftX >= 0 && grid.getCell(leftX, aboveY) == nullptr) {
        grid.swap(x, y, leftX, aboveY);
    }
    // Down-right
    else if (aboveY >= 0 && rightX < width && grid.getCell(rightX, aboveY) == nullptr) {
        grid.swap(x, y, rightX, aboveY);
    }
    // Left
    else if (leftX >= 0 && grid.getCell(leftX, y) == nullptr) {
        grid.swap(x, y, leftX, y);
    }
    // Right
    else if (rightX < width && grid.getCell(rightX, y) == nullptr) {
        grid.swap(x, y, rightX, y);
    }

    this->hasUpdated = true;
}

void Gas::interact(int x, int y, Simulation& sim) {
    this->Material::interact(x, y, sim);
}

sf::Color Gas::getColor() const {
    sf::Color coldColor = sf::Color(180, 180, 180);
    sf::Color hotColor = sf::Color(255, 200, 150);

    float t = (getTemperature() - 20.0f) / (100.0f - 20.0f);
    t = std::clamp(t, 0.0f, 1.0f);

    return Utils::lerpColor(coldColor, hotColor, t);
}