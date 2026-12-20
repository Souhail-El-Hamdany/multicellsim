#include "Organism.h"
#include "MulticellConfig.h"
#include "Utils.h"
#include "World.h"

#include <cmath>
#include <limits>
#include <random>

Organism::Organism(Vec2 position, float orientation)
	: position(position), orientation(orientation), alive(true), targetFood(nullptr) {
	cells.reserve(1);
	addCell(std::make_unique<Cell>(Vec2(0.0f, 0.0f), MulticellConfig::CELL_RADIUS));
}

float Organism::metabolize(float deltaTime) {
	float totalBurned = 0.0f;
	for (auto& cell : cells) {
		if (cell && cell->isAlive()) {
			totalBurned += cell->metabolize(deltaTime);
		}
	}
	return totalBurned;
}

void Organism::update(float deltaTime, World& world) {
	if (!alive) {
		return;
	}
	if (cells.empty()) {
		die();
		return;
	}
	metabolize(deltaTime);
	age += deltaTime;
	if (age >= MulticellConfig::MAX_AGE_SECONDS) {
		die();
		return;
	}
	if (getTotalEnergy() <= 0.0f) {
		die();
		return;
	}

	if (!targetFood || !targetFood->isAlive()) {
		targetFood = seekFood(world);
	}

	if (!targetFood) {
		wander(deltaTime, world);
		return;
	}

	Cell* eater = closestCellTo(targetFood->getPosition(), world, [](Cell* cell) { return cell->canConsume(); });
	if (!eater) {
		targetFood = nullptr;
		return;
	}

	const float eatRadius = eater->getRadius() + MulticellConfig::FOOD_RADIUS;
	const Vec2 toFood = toroidalDelta(eater->getPosition(), targetFood->getPosition(),
		world.getWidth(), world.getHeight());
	if (toFood.lengthSquared() <= eatRadius * eatRadius) {
		eater->consumeFood(targetFood, MulticellConfig::CELL_MAX_ENERGY);
		if (!targetFood->isAlive()) {
			targetFood = nullptr;
		}
		return;
	}

	const Vec2 toTarget = toroidalDelta(position, targetFood->getPosition(),
		world.getWidth(), world.getHeight());
	const Vec2 direction = toTarget.normalize();
	if (direction.lengthSquared() > 0.0f) {
		position += direction * (MulticellConfig::MOVEMENT_SPEED * deltaTime);
		orientation = std::atan2(direction.y, direction.x);
		syncCellPositions();
	}
}

void Organism::wander(float deltaTime, World& world) {
	std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
	const float angle = angleDist(world.getRng());
	const Vec2 direction(std::cos(angle), std::sin(angle));
	position += direction * (MulticellConfig::WANDER_SPEED * deltaTime);
	orientation = angle;
	syncCellPositions();
}

template<typename Func>
Cell* Organism::closestCellTo(Vec2 target, const World& world, Func predicate) const {
	Cell* best = nullptr;
	float bestDistanceSquared = std::numeric_limits<float>::max();
	for (const auto& cell : cells) {
		if (!cell || !cell->isAlive() || !cell->canConsume()) {
			continue;
		}
		const float distanceSquared = toroidalDistanceSquared(cell->getPosition(), target,
			world.getWidth(), world.getHeight());
		if (distanceSquared < bestDistanceSquared && predicate(cell.get())) {
			bestDistanceSquared = distanceSquared;
			best = cell.get();
		}
	}
	return best;
}

void Organism::addCell(std::unique_ptr<Cell> cell) {
	if (!cell) {
		return;
	}
	cells.push_back(std::move(cell));
	syncCellPositions();
}

void Organism::setPosition(Vec2 newPosition) {
	position = newPosition;
	syncCellPositions();
}

void Organism::setOrientation(float newOrientation) {
	orientation = newOrientation;
	syncCellPositions();
}

Vec2 Organism::getCenterOfMass() const {
	if (cells.empty()) {
		return position;
	}

	Vec2 center(0.0f, 0.0f);
	for (const auto& cell : cells) {
		center += cell->getPosition();
	}
	return center / static_cast<float>(cells.size());
}

void Organism::syncCellPositions() {
	for (auto& cell : cells) {
		cell->setPosition(position + polarToCartesian(cell->getPolarCoords(), orientation));
	}
}

float Organism::getTotalEnergy() const {
	float total = 0.0f;
	for (const auto& cell : cells) {
		if (cell && cell->isAlive()) {
			total += cell->getEnergy();
		}
	}
	return total;
}

size_t Organism::getAliveCellCount() const {
	size_t count = 0;
	for (const auto& cell : cells) {
		if (cell && cell->isAlive()) {
			++count;
		}
	}
	return count;
}

void Organism::die() {
	alive = false;
	targetFood = nullptr;
	for (auto& cell : cells) {
		if (cell) {
			cell->die();
		}
	}
}

Food* Organism::seekFood(World& world) {
	std::vector<Food*> foundFood;
	for (auto& cell : cells) {
		if (!cell || !cell->isAlive() || !cell->canConsume()) {
			continue;
		}
		Food* food = cell->senseFood(world.getFoodGrid(), world.getWidth(), world.getHeight());
		if (food) {
			foundFood.push_back(food);
		}
	}

	if (foundFood.empty()) {
		return nullptr;
	}

	Food* closestFood = foundFood[0];
	float closestDistanceSquared = toroidalDistanceSquared(closestFood->getPosition(), position,
		world.getWidth(), world.getHeight());
	for (size_t i = 1; i < foundFood.size(); ++i) {
		const float distanceSquared = toroidalDistanceSquared(foundFood[i]->getPosition(), position,
			world.getWidth(), world.getHeight());
		if (distanceSquared < closestDistanceSquared) {
			closestDistanceSquared = distanceSquared;
			closestFood = foundFood[i];
		}
	}
	return closestFood;
}
