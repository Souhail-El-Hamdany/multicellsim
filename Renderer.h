#pragma once

#include <SFML/Graphics.hpp>

class Simulation;

class Renderer {
private:
	sf::RenderWindow& window;
	Simulation& simulation;

	sf::Font font;
	sf::Text text;
	bool fontLoaded = false;
	sf::VertexArray organismCenters;
	sf::VertexArray cells;
	sf::VertexArray foods;
	sf::VertexArray visionCones;

public:
	Renderer(sf::RenderWindow& window, Simulation& simulation);

	void render();
	void updateStats();
	float FPS();
};
