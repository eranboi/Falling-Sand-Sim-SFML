#include "Simulation.hpp"
#include "Utils.hpp"
#include "MovableSolid.hpp"

void MovableSolid::update(int x, int y, Simulation& sim)
{
    int belowY = y + 1;
    int leftX = x - 1;
    int rightX = x + 1;

    Grid& grid = sim.getGrid();
    int width = sim.getWidth();
    int height = sim.getHeight();

    Material* below = (belowY < height) ? grid.getCell(x, belowY) : nullptr;

    if (below == nullptr || below -> isLiquid()) {
        grid.swap(x, y, x, belowY);
    }
    else {
        if (leftX >= 0 && grid.getCell(leftX, belowY) == nullptr) {
            grid.swap(x, y, leftX, belowY);
        }
        else if (rightX < width && grid.getCell(rightX, belowY) == nullptr) {
            grid.swap(x, y, rightX, belowY);
        }
    }

    this->hasUpdated = true;

}

void MovableSolid::interact(int x, int y, Simulation& sim)
{
    this->Material::interact(x, y, sim);
}

sf::Color MovableSolid::getColor() const
{
    return sf::Color();
}
