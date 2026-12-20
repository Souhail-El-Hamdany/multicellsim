#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <vector>

#include "Cell.h"
#include "Food.h"
#include "Genome.h"
#include "Utils.h"

class World;

class Organism {
private:
	std::vector<std::unique_ptr<Cell>> cells;
	Vec2 position;
	float orientation;
	bool alive;
	Genome genome;
	Food* targetFood;

	void syncCellPositions();
	template<typename Func>
	Cell* closestCellTo(Vec2 target, const World& world, Func predicate) const;
	void wander(float deltaTime, World& world);

public:
	Organism(Vec2 position = Vec2(0.0f, 0.0f), float orientation = 0.0f);

	void update(float deltaTime, World& world);
	void addCell(std::unique_ptr<Cell> cell);

	const std::vector<std::unique_ptr<Cell>>& getCells() const { return cells; }
	size_t getCellCount() const { return cells.size(); }

	Vec2 getPosition() const { return position; }
	void setPosition(Vec2 newPosition);
	Vec2 getCenterOfMass() const;

	float getOrientation() const { return orientation; }
	void setOrientation(float newOrientation);

	bool isAlive() const { return alive; }
	void die() { alive = false; }

	Food* seekFood(World& world);

	float getTotalEnergy() const;
};
