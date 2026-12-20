#include "Cell.h"
#include "MulticellConfig.h"

#include <algorithm>
#include <cmath>

Cell::Cell(Vec2 localOffset, float radius)
	: polarCoords(localOffset)
	, position(polarToCartesian(localOffset))
	, senses(MulticellConfig::CELL_SENSE_RANGE, MulticellConfig::CELL_FIELD_OF_VIEW)
	, heading(0.0f)
	, radius(radius)
	, energy(MulticellConfig::INITIAL_CELL_ENERGY)
	, alive(true) {
	halfFOVcos = std::cos(senses.y * 0.5f);
}

float Cell::gainEnergy(float amount, float maxEnergy) {
	const float space = std::max(0.0f, maxEnergy - energy);
	const float gained = std::min(amount, space);
	energy += gained;
	return gained;
}

float Cell::consumeFood(Food* food, float maxEnergy) {
	if (!food || !food->isAlive()) {
		return 0.0f;
	}

	const float taken = gainEnergy(food->getEnergy(), maxEnergy);
	food->setEnergy(food->getEnergy() - taken);
	if (food->getEnergy() <= 0.0001f) {
		food->die();
	}
	return taken;
}

float Cell::metabolize(float deltaTime) {
	if (!alive) {
		return 0.0f;
	}

	const float cost = MulticellConfig::CELL_METABOLISM_RATE * deltaTime;
	const float available = std::max(0.0f, energy);
	const float burned = std::min(cost, available);
	energy = available - burned;
	if (energy <= 0.0f) {
		energy = 0.0f;
		die();
	}
	return burned;
}

float Cell::burnEnergy(float amount) {
	if (!alive) {
		return 0.0f;
	}
	const float available = std::max(0.0f, energy);
	const float burned = std::min(std::max(0.0f, amount), available);
	energy = available - burned;
	return burned;
}

bool Cell::isInVision(Vec2 target, float worldWidth, float worldHeight) const {
	const Vec2 delta = toroidalDelta(position, target, worldWidth, worldHeight);
	const float distanceSquared = delta.lengthSquared();
	const float senseRange = senses.x;
	if (distanceSquared > senseRange * senseRange) {
		return false;
	}
	if (distanceSquared <= 1.0f) {
		return true;
	}

	const Vec2 forward(std::cos(heading), std::sin(heading));
	const float alignment = forward.dot(delta.normalize());
	return alignment >= halfFOVcos;
}

Food* Cell::senseFood(SpatialGrid<Food>& foodGrid, float worldWidth, float worldHeight) const {
	return foodGrid.nearest(position, senses.x,
		[this, worldWidth, worldHeight](Food* food) {
			return food->isAlive() && isInVision(food->getPosition(), worldWidth, worldHeight);
		});
}
