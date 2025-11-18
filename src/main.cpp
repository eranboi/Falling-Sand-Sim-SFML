#include <SFML/Graphics.hpp>
#include "Simulation.hpp"
int main()
{
    const int windowSize = 512; // Simulation Space
    const int uiHeight = 128; // UI Space
    const float cellSize = 4;
    int gridSize = windowSize / cellSize;

    sf::RenderWindow window(sf::VideoMode({ windowSize, windowSize + uiHeight }), "Falling Sand!", sf::Style::Default, sf::State::Windowed);
    Simulation sim = Simulation(gridSize, gridSize, cellSize);
    sim.start();

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
        }

        sim.handleInput(window);
      
        sim.update();
        window.clear();
        sim.draw(window);

        window.display();
    }
}