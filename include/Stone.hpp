#pragma once
#include "ImmovableSolid.hpp"

class Simulation;

class Stone : public ImmovableSolid {
public:
	Stone() : ImmovableSolid(5.0f, 25.0f, 3.0f) {}
	sf::Color getColor() const override;
};