#include "Material.hpp"
#include "Simulation.hpp"
#include <algorithm>

void Material::interact(int x, int y, Simulation& sim) {
    // Heat Transfer
    // ΔT = α × (T_neighbor - T_current) × Δt
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++) {
            // Skip self
            if (dx == 0 && dy == 0) continue;

            int neighborX = x + dx;
            int neighborY = y + dy;

            // Bounds check
            if (neighborX < 0 || neighborX >= sim.getWidth() ||
                neighborY < 0 || neighborY >= sim.getHeight()) {
                continue;
            }

            Material* neighborMat = sim.getGrid().getCell(neighborX, neighborY);

            // Null check
            if (neighborMat == nullptr) continue;

            float k1 = this->getConductivity();
            float k2 = neighborMat->getConductivity();

            // Calculate effective thermal conductivity using harmonic mean
            float k_eff = (2.0f * k1 * k2) / (k1 + k2);

            // Calculate the temperature difference
            float tempDiff = neighborMat->getTemperature() - this->getTemperature();

            // Handpicked value for transfer rate instead of using delta time
            float transferRate = k_eff * 0.001f;

            // Calculate the delta temp
            float deltaTemp = transferRate * tempDiff;

            // Prepare the new temperatures
            float newTemp1 = this->getTemperature() + deltaTemp;
            float newTemp2 = neighborMat->getTemperature() - deltaTemp;

            // Clamp the temperatures
            newTemp1 = std::clamp(newTemp1, -273.0f, 5000.0f);
            newTemp2 = std::clamp(newTemp2, -273.0f, 5000.0f);

            // Set the new temperature
            this->setTemperature(newTemp1);
            neighborMat->setTemperature(newTemp2);
        }
    }
}