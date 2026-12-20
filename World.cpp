#include "World.h"
#include "MulticellConfig.h"

#include <algorithm>
#include <cmath>
#include <memory>

World::World(float width, float height)
	: width(width), height(height), seed(MulticellConfig::SIMULATION_SEED), rng(seed), organismGrid(width, height, MulticellConfig::GRID_CELL_SIZE), foodGrid(width, height, MulticellConfig::GRID_CELL_SIZE) {
	organisms.reserve(MulticellConfig::INITIAL_CREATURE_COUNT);
	foods.reserve(MulticellConfig::TARGET_FOOD_COUNT);
}

void World::reset(unsigned int newSeed) {
	organisms.clear();
	pendingAdditions.clear();
	pendingRemovals.clear();
	foods.clear();
	pendingFoodRemovals.clear();
	organismGrid.clear();
	foodGrid.clear();
	births = 0;
	deaths = 0;
	setSeed(newSeed);
}

void World::setSeed(unsigned int newSeed) {
	seed = newSeed;
	rng.seed(newSeed);
}

Vec2 World::randomPosition() {
	std::uniform_real_distribution<float> xDist(0.0f, width);
	std::uniform_real_distribution<float> yDist(0.0f, height);
	return Vec2(xDist(rng), yDist(rng));
}

Vec2 World::randomPosition(Vec2 origin, float minDistance, float maxDistance) {
	std::uniform_real_distribution<float> angleDist(0.0f, 2.0f * PI);
	const float lo = std::min(minDistance, maxDistance);
	const float hi = std::max(minDistance, maxDistance);
	const float angle = angleDist(rng);
	const float distance = std::uniform_real_distribution<float>(lo, hi)(rng);
	return Vec2(origin.x + distance * std::cos(angle), origin.y + distance * std::sin(angle));
}

void World::update(float deltaTime) {
	updateFood();
	foodGrid.rebuildGrid(foods);
	organismGrid.rebuildGrid(organisms);

	for (const auto& organism : organisms) {
		if (organism->isAlive()) {
			organism->update(deltaTime, *this);
		}
	}

	handleBoundaries();
	processQueues();

	foodGrid.rebuildGrid(foods);
	organismGrid.rebuildGrid(organisms);
}

void World::populate() {
	for (int i = 0; i < MulticellConfig::INITIAL_CREATURE_COUNT; ++i) {
		auto creature = std::make_unique<Organism>(randomPosition());
		addOrganism(std::move(creature));
	}

	for (int i = 0; i < MulticellConfig::TARGET_FOOD_COUNT; ++i) {
		addFood(std::make_unique<Food>(randomPosition(), MulticellConfig::FOOD_ENERGY, MulticellConfig::FOOD_RADIUS));
	}

	foodGrid.rebuildGrid(foods);
	organismGrid.rebuildGrid(organisms);
}

void World::handleBoundaries() { // toroidal
	auto wrapAxis = [](float& value, float extent) {
		value = std::fmod(value, extent);
		if (value < 0.0f) {
			value += extent;
		}
	};

	for (auto& organism : organisms) {
		if (organism->isAlive()) {
			Vec2 pos = organism->getPosition();
			wrapAxis(pos.x, width);
			wrapAxis(pos.y, height);
			organism->setPosition(pos);
		}
	}
	for (auto& food : foods) {
		if (food && food->isAlive()) {
			Vec2 pos = food->getPosition();
			wrapAxis(pos.x, width);
			wrapAxis(pos.y, height);
			food->setPosition(pos);
		}
	}
}

void World::addOrganism(std::unique_ptr<Organism> organism) {
	if (organism) {
		organisms.push_back(std::move(organism));
	}
}

void World::queueOrganismForAddition(std::unique_ptr<Organism> organism) {
	if (organism) {
		pendingAdditions.push_back(std::move(organism));
	}
}

void World::queueOrganismForRemoval(Organism* organism) {
	if (organism) {
		pendingRemovals.insert(organism);
	}
}

void World::addFood(std::unique_ptr<Food> food) {
	if (food) {
		foods.push_back(std::move(food));
	}
}

void World::processQueues() {
	int added = 0;
	for (auto& organism : pendingAdditions) {
		if (organism) {
			organisms.push_back(std::move(organism));
			++added;
		}
	}
	births += added;
	pendingAdditions.clear();

	const size_t organismsBefore = organisms.size();
	organisms.erase(std::remove_if(organisms.begin(), organisms.end(),
		[this](const auto& organism) {
			return !organism || !organism->isAlive() || pendingRemovals.count(organism.get()) > 0;
		}), organisms.end());
	deaths += static_cast<int>(organismsBefore - organisms.size());
	pendingRemovals.clear();

	foods.erase(std::remove_if(foods.begin(), foods.end(),
		[this](const auto& food) {
			return !food || !food->isAlive() || pendingFoodRemovals.count(food.get()) > 0;
		}), foods.end());
	pendingFoodRemovals.clear();
}

MulticellStats World::getStats() const {
	MulticellStats stats;
	stats.births = births;
	stats.deaths = deaths;
	for (const auto& food : foods) {
		if (food && food->isAlive()) {
			++stats.foodCount;
		}
	}

	float totalOrganismEnergy = 0.0f;
	float totalCellEnergy = 0.0f;

	for (const auto& organism : organisms) {
		if (!organism->isAlive()) {
			continue;
		}

		const int cellCount = static_cast<int>(organism->getAliveCellCount());
		++stats.organismCount;
		stats.totalCellCount += cellCount;
		stats.maxCellsPerOrganism = std::max(stats.maxCellsPerOrganism, cellCount);
		if (cellCount == 1) {
			++stats.unicellularCount;
		}
		else if (cellCount > 1) {
			++stats.multicellularCount;
		}

		totalOrganismEnergy += organism->getTotalEnergy();
		for (const auto& cell : organism->getCells()) {
			if (cell && cell->isAlive()) {
				totalCellEnergy += cell->getEnergy();
			}
		}
	}

	if (stats.organismCount > 0) {
		stats.avgOrganismEnergy = totalOrganismEnergy / static_cast<float>(stats.organismCount);
		stats.avgCellsPerOrganism = static_cast<float>(stats.totalCellCount) / static_cast<float>(stats.organismCount);
	}
	if (stats.totalCellCount > 0) {
		stats.avgCellEnergy = totalCellEnergy / static_cast<float>(stats.totalCellCount);
	}

	return stats;
}

void World::updateFood() {
	int aliveFood = 0;
	for (const auto& food : foods) {
		if (food && food->isAlive()) {
			++aliveFood;
		}
	}

	while (aliveFood < MulticellConfig::TARGET_FOOD_COUNT) {
		addFood(std::make_unique<Food>(randomPosition(), MulticellConfig::FOOD_ENERGY, MulticellConfig::FOOD_RADIUS));
		++aliveFood;
	}
}

Vec2 World::wrapPosition(const Vec2& pos) const {
	auto wrapAxis = [](float value, float extent) {
		value = std::fmod(value, extent);
		return value < 0.0f ? value + extent : value;
	};
	return Vec2(wrapAxis(pos.x, width), wrapAxis(pos.y, height));
}
