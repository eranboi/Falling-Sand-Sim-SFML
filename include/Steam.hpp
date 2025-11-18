#pragma once
#include "Gas.hpp"

class Simulation;

class Steam : public Gas {
public:
	Steam() : Gas(0.1f, 50.0f, 0.2f) {}
	sf::Color getColor() const override;
};