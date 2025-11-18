#pragma once
#include "MovableSolid.hpp"

class Simulation;

class Sand : public MovableSolid {
public:
	Sand() : MovableSolid(2.5f, 25.0f, 0.8f) {}

	sf::Color getColor() const override;
};