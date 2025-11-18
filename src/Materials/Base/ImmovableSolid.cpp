#include "ImmovableSolid.hpp"
#include "Simulation.hpp"

void ImmovableSolid::update(int x, int y, Simulation& sim)
{
}

void ImmovableSolid::interact(int x, int y, Simulation& sim)
{
    this->Material::interact(x, y, sim);

}

sf::Color ImmovableSolid::getColor() const {
    return sf::Color::White;
}
