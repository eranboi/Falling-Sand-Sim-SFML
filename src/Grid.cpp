#include "Grid.hpp"

Grid::Grid(int width, int height) : 
	width(width), 
	height(height), 
	cells(width * height, nullptr){}

void Grid::setCell(int x, int y, Material* newMat) {
	if (x >= 0 && x < width && y >= 0 && y < height) {
		int index = y * width + x;
		if (cells[index] != newMat) {
			// delete cells[index];
			cells[index] = newMat;
		}
	}
}

Material* Grid::getCell(int x, int y) const {
	return cells[y * width + x];
}

void Grid::swap(int x1, int y1, int x2, int y2) {
	// Bound check
	if (x1 < 0 || x1 >= width || y1 < 0 || y1 >= height) return;
	if (x2 < 0 || x2 >= width || y2 < 0 || y2 >= height) return;
	
	// Same cell check
	if (x1 == x2 && y1 == y2) return;

	Material* mat1 = getCell(x1, y1);
	Material* mat2 = getCell(x2, y2);
	setCell(x1, y1, mat2);
	setCell(x2, y2, mat1);
}

Grid::~Grid() {
	for (Material* cell : cells) {
		delete cell;
	}
}