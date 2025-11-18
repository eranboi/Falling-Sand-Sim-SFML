#pragma once
#include "Liquid.hpp"

class Simulation;

class Water : public Liquid {
public:
	Water() : Liquid(1.0f, 25.0f, 0.6f) {}
	sf::Color getColor() const override;
	void interact(int x, int y, Simulation& sim) override;
};