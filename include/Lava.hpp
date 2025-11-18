#pragma once
#include "Liquid.hpp"

class Simulation;

class Lava : public Liquid {
public:
	Lava() : Liquid(3.1f, 1200.0f, 2.0f) {}
	sf::Color getColor() const override;
	void interact(int x, int y, Simulation& sim) override;
};