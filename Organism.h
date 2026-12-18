#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

#include "Cell.h"

class World;

class Organism {
private:
	std::vector<std::unique_ptr<Cell>> cells;
	sf::Vector2f position;
	float orientation;
	bool alive;

	void syncCellPositions();

public:
	Organism(sf::Vector2f position = sf::Vector2f(0.0f, 0.0f), float orientation = 0.0f);

	void update(float deltaTime, World& world);
	void addCell(std::unique_ptr<Cell> cell);

	const std::vector<std::unique_ptr<Cell>>& getCells() const { return cells; }
	size_t getCellCount() const { return cells.size(); }

	sf::Vector2f getPosition() const { return position; }
	void setPosition(sf::Vector2f newPosition);
	sf::Vector2f getCenterOfMass() const;

	float getOrientation() const { return orientation; }
	void setOrientation(float newOrientation);

	bool isAlive() const { return alive; }
	void die() { alive = false; }

	float getTotalEnergy() const;
};
