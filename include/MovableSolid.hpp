#pragma once
#include "Material.hpp"

class MovableSolid : public Material {
public:
    MovableSolid(float density = 2.5f, float temperature = 25.0f, float heatConductivity = 1.0f)
        : Material(density, temperature, heatConductivity) {}

    bool isSolid() const override { return true; }
    bool isLiquid() const override { return false; }
    bool isGas() const override { return false; }

    void update(int x, int y, Simulation& sim) override;
    void interact(int x, int y, Simulation& sim) override;

    sf::Color getColor() const override;
};
