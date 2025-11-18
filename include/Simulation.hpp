#pragma once
#include <SFML/Graphics.hpp>
#include "Grid.hpp"

enum class MaterialType { Empty, Sand, Water, Gas, Lava, Stone, Acid, Steam };


class Simulation {
public:
	Simulation(int width, int height, int cellSize);
	void start();
	void update();
	void draw(sf::RenderTarget& target);
	void drawUI(sf::RenderTarget& target);
	Material* createMaterialByType(MaterialType type);
	void handleInput(const sf::RenderWindow& window);
	Grid& getGrid() { return grid; }
	void setCurrentMaterial(MaterialType type);
	MaterialType getCurrentMaterial() const;
	int getWidth() const { return width; }
	int getHeight() const { return height; }
private:
	Grid grid;
	int width;
	int height;
	int cellSize;
	MaterialType currentMaterial = MaterialType::Sand;
};