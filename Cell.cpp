#include "Cell.h"
#include "MulticellConfig.h"

#include <algorithm>
#include <cmath>

Cell::Cell(Vec2 localOffset, const CellTraits& traits)
	: polarCoords(localOffset)
	, position(polarToCartesian(localOffset))
	, traits(traits)
	, heading(0.0f)
	, energy(MulticellConfig::INITIAL_CELL_ENERGY)
	, alive(true) {
	halfFOVcos = std::cos(traits.FOV * 0.5f);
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

	const float taken = gainEnergy(food->getEnergy() * traits.consumerPct / 100.0f, maxEnergy);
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

	const float cost = traits.metabolismRate * deltaTime * traits.radius;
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
	const float senseRange = traits.senseRange;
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
	if (traits.sensorPct <= 1.0f) {
		return nullptr;
	}
	return foodGrid.nearest(position,traits.senseRange,
		[this, worldWidth, worldHeight](Food* food) {
			return food->isAlive() && isInVision(food->getPosition(), worldWidth, worldHeight);
		});
}

bool Cell::canConsume() const {
	return traits.consumerPct > 1.0f;
}

Vec2 Cell::genForce(float bodyRotation) const {
	const Vec2 offset = polarToCartesian(polarCoords, bodyRotation);
	const float dist = offset.length();
	if (dist < 1e-6f || traits.motorPct <= 0.0f) {
		return Vec2(0.0f, 0.0f);
	}
	return offset * (traits.motorPct * traits.radius / dist);
}

float Cell::produceEnergy(float deltaTime, float lightLevel) {
	if (!alive || traits.producerPct <= 0.0f) {
		return 0.0f;
	}

	const float produced = traits.producerPct * deltaTime * lightLevel * traits.radius * traits.radius
		* MulticellConfig::PRODUCER_ENERGY_PER_LIGHT_UNIT / 100.0f;
	return gainEnergy(produced, MulticellConfig::CELL_MAX_ENERGY);
}
