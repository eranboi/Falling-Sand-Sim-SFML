#pragma once
#include <vector>
#include "Material.hpp"
#include <SFML/Graphics.hpp>



class Grid {
public:
	Grid(int width, int height);
	~Grid();
	void setCell(int x, int y, Material* mat);
	Material* getCell(int x, int y) const;
	void swap(int x1, int y1, int x2, int y2);
private:
	int width;
	int height;
	std::vector<Material*> cells;
};