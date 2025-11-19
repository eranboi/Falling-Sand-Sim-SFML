# SFML Falling Sand Simulation

A high-performance cellular automata physics simulation built with **Modern C++** and **SFML 3.0**. Beyond standard particle physics, this project implements a thermodynamic system simulating heat transfer, conductivity, and phase transitions between states of matter.

![Demo GIF](Media/gameplay_demo.gif)

## Technical Highlights

### 1. Thermodynamic System & Heat Transfer
Unlike typical falling sand games, every particle in this simulation possesses temperature and thermal conductivity properties.
- **Realistic Conduction:** Implements a heat transfer algorithm using the **Harmonic Mean** of adjacent materials' conductivity to calculate realistic heat spread (`k_eff`).
- **Phase Transitions:** Materials dynamically change state based on temperature.
  - *Example:* **Lava** cools down over time (or upon contact with water/air) and solidifies into **Stone**.
  - *Example:* **Water** can evaporate into **Gas** (Steam) when heated.

### 2. Modern C++ & SFML 3 Implementation
This project is built on the latest **SFML 3.0.2**, utilizing modern C++ standards.
- **Type-Safe Event Handling:** Leverages SFML 3's new `std::optional` based event polling and `event.is<T>()` pattern.
- **OOP Architecture:** Modular design using a polymorphic `Material` base class with specialized derived behaviors.
- **Effective Resource Management:** Proper object lifecycle handling ensuring no memory leaks during simulation.

### 3. Simulation Physics
- **Efficient Data Structure:** Uses a flattened 1D array representation for the 2D grid to maximize CPU cache locality and performance.
- **Particle Capacity:** Capable of simulating over 16,000 interactive particles (128x128 grid) at 60 FPS.
- **Density-Based Displacement:** Implements logic for liquids displacing solids and gases rising.

## Controls
- **Left Mouse Button:** Spawn the selected material.
- **UI Toolbar:** Click the icons at the bottom to select materials:
  - **Empty** (Eraser)
  - **Sand**
  - **Water**
  - **Gas**
  - **Lava**
  - **Stone**

## Tech Stack
- **Language:** C++ (C++17 Standard)
- **Library:** SFML 3.0.2 (Simple and Fast Multimedia Library)
- **IDE:** Visual Studio 2022
- **Build System:** MSBuild / CMake

## Build Instructions

Since this project uses **SFML 3.0.2**, you must link the library manually.

1. **Clone the Repository**

2. **Prerequisites**
- Download **SFML 3.0.2** (Visual C++ binaries) from the [official website](https://www.sfml-dev.org/).

3. **Visual Studio Configuration**
- Open the `.sln` file.
- Right-click the Project -> **Properties**.
- **C/C++ > General > Additional Include Directories**: Add the path to `SFML-3.0.2\include`.
- **Linker > General > Additional Library Directories**: Add the path to `SFML-3.0.2\lib`.
- **Linker > Input > Additional Dependencies**:
  - `sfml-graphics.lib`
  - `sfml-window.lib`
  - `sfml-system.lib`

4. **Run**
- Build the solution.
- Run the simulation!

## License
This project is open-source and available under the MIT License.