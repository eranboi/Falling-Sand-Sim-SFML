#pragma once
#include "Material.hpp"

class Gas : public Material {
public:
	Gas(float density = 0.2f, float temperature = 20.0f, float heatConductivity = 0.1f)
        : Material(density, temperature, heatConductivity) {}
    bool isSolid() const override { return false; }
    bool isLiquid() const override { return false; }
    bool isGas() const override { return true; }

    void update(int x, int y, Simulation& sim) override;
    void interact(int x, int y, Simulation& sim) override;
    sf::Color getColor() const override;

};