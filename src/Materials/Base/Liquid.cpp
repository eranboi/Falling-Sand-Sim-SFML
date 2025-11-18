#include "Simulation.hpp"
#include "Utils.hpp"
#include "Liquid.hpp"

void Liquid::update(int x, int y, Simulation& sim) {
    Grid& grid = sim.getGrid();
    int width = sim.getWidth();
    int height = sim.getHeight();

    int belowY = y + 1;
    int leftX = x - 1;
    int rightX = x + 1;

    Material* below = (belowY < height) ? grid.getCell(x, belowY) : nullptr;


    // Down
    if (below == nullptr || below->getDensity() < this->getDensity()) {
        grid.swap(x, y, x, belowY);
    }
    // Down-left
    else if (belowY < height && leftX >= 0 && grid.getCell(leftX, belowY) == nullptr) {
        grid.swap(x, y, leftX, belowY);
    }
    // Down-right
    else if (belowY < height && rightX < width && grid.getCell(rightX, belowY) == nullptr) {
        grid.swap(x, y, rightX, belowY);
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

void Liquid::interact(int x, int y, Simulation& sim) {
    this->Material::interact(x, y, sim);
}

sf::Color Liquid::getColor() const
{
    return sf::Color::Green;
}
