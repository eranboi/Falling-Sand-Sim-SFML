#include "Simulation.hpp"
#include "Sand.hpp"
#include "Water.hpp"
#include "Gas.hpp"
#include "Lava.hpp"
#include "Stone.hpp"
#include <iostream>

Simulation::Simulation(int width, int height, int cellSize) :
	width(width),
	height(height),
	cellSize(cellSize),
	grid(width, height)
{ }

void Simulation::start()
{
	
}

void Simulation::update() {
	for (int y = height - 1; y >= 0; --y) {
		for (int x = 0; x < width; ++x) {
			Material* mat = grid.getCell(x, y);
			if (mat && !mat->hasUpdated) {
				mat->interact(x, y, *this);
				mat->update(x, y, *this);
			}
		}
	}

	for (int y = 0; y < height; ++y) {
		for (int x = 0; x < width; ++x) {
			Material* mat = grid.getCell(x, y);
			if (mat) mat->hasUpdated = false;
		}
	}
}

void Simulation::draw(sf::RenderTarget& target) {
	sf::RectangleShape cellShape;
	cellShape.setSize(sf::Vector2f(cellSize, cellSize));


	for (int x = 0; x < width; x++) {
		for (int y = 0; y < height; y++) {
			Material* mat = grid.getCell(x, y);

			if (mat) {
				cellShape.setFillColor(mat->getColor());
			}
			else {
				cellShape.setFillColor(sf::Color(40, 40, 40));
			}
			sf::Vector2f pos = sf::Vector2f(x*cellSize, y*cellSize);
			cellShape.setPosition(pos);
			target.draw(cellShape);
		}
	}

	drawUI(target);
}

void Simulation::handleInput(const sf::RenderWindow& window) {
	sf::Vector2i pixelPos = sf::Mouse::getPosition(window);

	// UI click detection (UI area starts at height*cellSize)
	if (pixelPos.y > height * cellSize) {
		int index = (pixelPos.x - 10) / (32 + 10);
		if (index == 0) currentMaterial = MaterialType::Empty;
		if (index == 1) currentMaterial = MaterialType::Sand;
		if (index == 2) currentMaterial = MaterialType::Water;
		if (index == 3) currentMaterial = MaterialType::Gas;
		if (index == 4) currentMaterial = MaterialType::Lava;
		if (index == 5) currentMaterial = MaterialType::Stone;
		return;
	}

	// regular sim click
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
		sf::Vector2i mousePos = sf::Mouse::getPosition(window);
		int x = mousePos.x / cellSize;
		int y = mousePos.y / cellSize;

		if (x >= 0 && y >= 0 && x < width && y < height) {
			Material* mat = createMaterialByType(currentMaterial);
			grid.setCell(x, y, mat);
		}
	}
}

void Simulation::drawUI(sf::RenderTarget& target) {
	const int iconSize = 32;
	const int padding = 10;
	float uiY = height * cellSize + padding; // artık 1024px aşağı

	for (int i = 0; i < 6; i++) {
		sf::RectangleShape button(sf::Vector2f(iconSize, iconSize));
		button.setPosition(sf::Vector2f(padding + i * (iconSize + padding), uiY));

		// Materyal rengini koy
		switch (i) {
		case 0: button.setFillColor(sf::Color::Black); break;  // Empty
		case 1: button.setFillColor(sf::Color(194, 178, 128)); break; // Sand
		case 2: button.setFillColor(sf::Color::Cyan); break;  // Water
		case 3: button.setFillColor(sf::Color::White); break;  // Gas
		case 4: button.setFillColor(sf::Color::Red); break;  // Lava
		case 5: button.setFillColor(sf::Color(60, 60, 60)); break;  // Stone
		}

		if (currentMaterial == static_cast<MaterialType>(i)) {
			button.setOutlineThickness(2);
			button.setOutlineColor(sf::Color::White);
		}

		target.draw(button);
	}
}

void Simulation::setCurrentMaterial(MaterialType type) {
	currentMaterial = type;
}

MaterialType Simulation::getCurrentMaterial() const {
	return currentMaterial;
}

Material* Simulation::createMaterialByType(MaterialType type) {
	switch (type) {
	case MaterialType::Sand:
		return new Sand();
	case MaterialType::Water:
		return new Water();
	case MaterialType::Gas:
		return new Gas();
	case MaterialType::Lava:
		return new Lava();
	case MaterialType::Stone:
		return new Stone();
	case MaterialType::Empty:
	default:
		return nullptr;
	}
}

