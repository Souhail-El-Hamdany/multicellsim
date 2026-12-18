#pragma once

#include <SFML/Graphics.hpp>

class Cell {
private:
	sf::Vector2f localOffset;
	sf::Vector2f position;
	float radius;
	sf::Color color;
	float energy;
	bool alive;

public:
	Cell(sf::Vector2f localOffset, float radius, sf::Color color);

	sf::Vector2f getLocalOffset() const { return localOffset; }
	void setLocalOffset(sf::Vector2f offset) { localOffset = offset; }

	sf::Vector2f getPosition() const { return position; }
	void setPosition(sf::Vector2f newPosition) { position = newPosition; }

	float getRadius() const { return radius; }
	void setRadius(float newRadius) { radius = newRadius; }

	sf::Color getColor() const { return color; }
	void setColor(sf::Color newColor) { color = newColor; }

	float getEnergy() const { return energy; }
	void setEnergy(float newEnergy) { energy = newEnergy; }

	bool isAlive() const { return alive; }
	void die() { alive = false; }
};
