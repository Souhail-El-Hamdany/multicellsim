#pragma once

#include <SFML/Graphics.hpp>
#include "Food.h"
#include "SpatialGrid.h"
#include "Utils.h"
#include "Genome.h"

class Cell { // Cell color is determined by kind (unordered map)
private:
	Vec2 polarCoords; // organism-local polar coords: x = angle radians, y = range from organism center
	Vec2 position; // absolute position in world coordinates
	CellTraits traits;
	float heading;
	float energy;
	bool alive;
	float halfFOVcos;
	float mass;

public:
	Cell(Vec2 localOffset, const CellTraits& traits = CellTraits{});

	Vec2 getPolarCoords() const { return polarCoords; }
	void setPolarCoords(Vec2 newPolarCoords) { polarCoords = newPolarCoords; }

	Vec2 getPosition() const { return position; }
	void setPosition(Vec2 newPosition) { position = newPosition; }

	float getRadius() const { return traits.radius; }
	const CellTraits& getTraits() const { return traits; }

	float getHeading() const { return heading; }
	void setHeading(float newHeading) { heading = newHeading; }

	float getEnergy() const { return energy; }
	void setEnergy(float newEnergy) { energy = newEnergy < 0.0f ? 0.0f : newEnergy; }

	float gainEnergy(float amount, float maxEnergy);
	float consumeFood(Food* food, float maxEnergy);
	float metabolize(float deltaTime);
	float burnEnergy(float amount);

	bool isInVision(Vec2 target, float worldWidth, float worldHeight) const;
	Food* senseFood(SpatialGrid<Food>& foodGrid, float worldWidth, float worldHeight) const;

	bool isAlive() const { return alive; }
	void die() { alive = false; }

	bool canConsume() const;

	Vec2 genForce(float bodyRotation) const;
	float produceEnergy(float deltaTime, float lightLevel);
};
