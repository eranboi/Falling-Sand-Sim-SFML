#pragma once

#include <SFML/Graphics.hpp>

class Simulation;

class Material {
public:
	Material(float density = 1.0f, float temperature = 20.0f, float heatConductivity = 1.0f)
		: density(density), temperature(temperature), heatConductivity(heatConductivity){
	}
	virtual ~Material() = default;

	virtual void update(int x, int y, Simulation& sim) = 0;
	virtual void interact(int x, int y, Simulation& sim);
	virtual sf::Color getColor() const = 0;

	// Getter fonksiyonlarý
	float getDensity() const { return density; }
	float getTemperature() const { return temperature; }
	float getConductivity() const { return heatConductivity; }
	virtual bool isSolid() const = 0;
	virtual bool isLiquid() const = 0;
	virtual bool isGas() const = 0;


	// Setter fonksiyonlarý
	void setDensity(float d) { density = d; }
	void setTemperature(float t) { temperature = t; }

	bool hasUpdated = false;

private:
	float density;
	float temperature = 20.0f;
	float heatConductivity = 1.5f;

};

