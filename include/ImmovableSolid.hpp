#pragma once
#include "Material.hpp"

class ImmovableSolid : public Material {
public:
    ImmovableSolid(float density = 5.0f, float temperature = 25.0f, float heatConductivity = 3.0f)
        : Material(temperature, density, heatConductivity) {}
    bool isSolid() const override { return true; }
    bool isLiquid() const override { return false; }
    bool isGas() const override { return false; }

    void update(int x, int y, Simulation& sim) override;
    void interact(int x, int y, Simulation& sim) override;

    sf::Color getColor() const override;


};
