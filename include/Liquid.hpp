#pragma once
#include "Material.hpp"

class Simulation;

class Liquid : public Material {
public:
	Liquid(float density = 2.5f, float temperature = 25.0f, float heatConductivity = 0.6f)
		: Material(density, temperature, heatConductivity) {
	}

	bool isSolid() const override { return false; }
	bool isLiquid() const override { return true; }
	bool isGas() const override { return false; }

	void update(int x, int y, Simulation& sim) override;
	void interact(int x, int y, Simulation& sim) override;

	sf::Color getColor() const override;
};