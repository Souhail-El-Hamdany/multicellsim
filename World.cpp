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
	resetEnergyFlux();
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
	std::uniform_real_distribution<float> orientationDist(0.0f, 2.0f * PI);
	std::uniform_real_distribution<float> energyDist(
		MulticellConfig::INITIAL_CELL_ENERGY * 0.5f, MulticellConfig::INITIAL_CELL_ENERGY);
	std::uniform_real_distribution<float> offsetAngleDist(0.0f, 2.0f * PI);
	std::uniform_real_distribution<float> offsetRangeDist(2.0f, 8.0f);

	for (int i = 0; i < MulticellConfig::INITIAL_CREATURE_COUNT; ++i) {
		Genome genome;
		genome.randomize(rng);
		const Vec2 cellOffset(offsetAngleDist(rng), offsetRangeDist(rng));
		auto creature = std::make_unique<Organism>(randomPosition(), orientationDist(rng), genome, cellOffset);
		for (const auto& cell : creature->getCells()) {
			if (cell && cell->isAlive()) {
				cell->setEnergy(energyDist(rng));
			}
		}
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
			return !food || pendingFoodRemovals.count(food.get()) > 0;
		}), foods.end());
	pendingFoodRemovals.clear();

	// Defer erasure of newly dead food by one tick: organisms hold raw
	// Food* targets and must be able to observe isAlive()==false before
	// the object is freed, otherwise targetFood becomes a dangling pointer.
	for (const auto& food : foods) {
		if (food && !food->isAlive()) {
			pendingFoodRemovals.insert(food.get());
		}
	}
}

MulticellStats World::getStats() const {
	MulticellStats stats;
	stats.births = births;
	stats.deaths = deaths;
	stats.energyProduced = energyProduced;
	stats.energyConsumed = energyConsumed;
	stats.energyMetabolized = energyMetabolized;
	for (const auto& food : foods) {
		if (food && food->isAlive()) {
			++stats.foodCount;
		}
	}

	float totalOrganismEnergy = 0.0f;
	float totalCellEnergy = 0.0f;

	float consumerSum = 0.0f, consumerSq = 0.0f;
	float motorSum = 0.0f, motorSq = 0.0f;
	float producerSum = 0.0f, producerSq = 0.0f;
	float sensorSum = 0.0f, sensorSq = 0.0f;
	float storageSum = 0.0f, storageSq = 0.0f;
	float radiusSum = 0.0f, radiusSq = 0.0f;
	float senseRangeSum = 0.0f, senseRangeSq = 0.0f;
	float metabolismSum = 0.0f, metabolismSq = 0.0f;
	float genomeCellsSum = 0.0f;
	std::vector<std::vector<float>> genomeTraitVectors;

	for (const auto& organism : organisms) {
		if (!organism->isAlive()) {
			continue;
		}

		const int cellCount = static_cast<int>(organism->getAliveCellCount());
		++stats.organismCount;
		genomeCellsSum += static_cast<float>(organism->getGenome().cellTraits.size());
		std::vector<float> traitVector = organism->getGenome().normalizedTraitVector();
		if (!traitVector.empty()) {
			genomeTraitVectors.push_back(std::move(traitVector));
		}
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
				const CellTraits& traits = cell->getTraits();
				consumerSum += traits.consumerPct; consumerSq += traits.consumerPct * traits.consumerPct;
				motorSum += traits.motorPct; motorSq += traits.motorPct * traits.motorPct;
				producerSum += traits.producerPct; producerSq += traits.producerPct * traits.producerPct;
				sensorSum += traits.sensorPct; sensorSq += traits.sensorPct * traits.sensorPct;
				storageSum += traits.storagePct; storageSq += traits.storagePct * traits.storagePct;
				radiusSum += traits.radius; radiusSq += traits.radius * traits.radius;
				senseRangeSum += traits.senseRange; senseRangeSq += traits.senseRange * traits.senseRange;
				metabolismSum += traits.metabolismRate; metabolismSq += traits.metabolismRate * traits.metabolismRate;
			}
		}
	}

	if (stats.organismCount > 0) {
		stats.avgOrganismEnergy = totalOrganismEnergy / static_cast<float>(stats.organismCount);
		stats.avgCellsPerOrganism = static_cast<float>(stats.totalCellCount) / static_cast<float>(stats.organismCount);
		stats.avgGenomeCells = genomeCellsSum / static_cast<float>(stats.organismCount);
	}
	if (stats.totalCellCount > 0) {
		stats.avgCellEnergy = totalCellEnergy / static_cast<float>(stats.totalCellCount);

		const float n = static_cast<float>(stats.totalCellCount);
		auto fillTraitStats = [n](float sum, float sq, float& avg, float& stdDev) {
			avg = sum / n;
			stdDev = std::sqrt(std::max(0.0f, sq / n - avg * avg));
		};
		fillTraitStats(consumerSum, consumerSq, stats.avgConsumerPct, stats.stdDevConsumerPct);
		fillTraitStats(motorSum, motorSq, stats.avgMotorPct, stats.stdDevMotorPct);
		fillTraitStats(producerSum, producerSq, stats.avgProducerPct, stats.stdDevProducerPct);
		fillTraitStats(sensorSum, sensorSq, stats.avgSensorPct, stats.stdDevSensorPct);
		fillTraitStats(storageSum, storageSq, stats.avgStoragePct, stats.stdDevStoragePct);
		fillTraitStats(radiusSum, radiusSq, stats.avgRadius, stats.stdDevRadius);
		fillTraitStats(senseRangeSum, senseRangeSq, stats.avgSenseRange, stats.stdDevSenseRange);
		fillTraitStats(metabolismSum, metabolismSq, stats.avgMetabolismRate, stats.stdDevMetabolismRate);
	}

	// Genome diversity: mean pairwise Euclidean distance over normalized
	// blueprint trait vectors. Bounded by population size (<= MAX_POPULATION).
	double distanceSum = 0.0;
	int pairCount = 0;
	for (size_t i = 0; i < genomeTraitVectors.size(); ++i) {
		for (size_t j = i + 1; j < genomeTraitVectors.size(); ++j) {
			double distSq = 0.0;
			const size_t dims = std::min(genomeTraitVectors[i].size(), genomeTraitVectors[j].size());
			for (size_t k = 0; k < dims; ++k) {
				const double d = static_cast<double>(genomeTraitVectors[i][k]) - genomeTraitVectors[j][k];
				distSq += d * d;
			}
			distanceSum += std::sqrt(distSq);
			++pairCount;
		}
	}
	if (pairCount > 0) {
		stats.genomeDiversity = static_cast<float>(distanceSum / static_cast<double>(pairCount));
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

float World::getLightLevel(Vec2 pos) const {
	if (lightMode == LightMode::Uniform) {
		return lightLevel;
	}
	// light disperses the farther away from the center of the world
	const Vec2 center(width * 0.5f, height * 0.5f);
	const Vec2 delta = toroidalDelta(pos, center, width, height);
	const float distanceSquaredFromCenter = delta.lengthSquared();
	const float maxDistance = std::sqrt(width * width + height * height) * 0.5f;
	const float normalized = distanceSquaredFromCenter / (maxDistance * maxDistance);
	const float gradient = lightMode == LightMode::RadialCenter ? 1.0f - normalized : normalized;
	return std::max(0.0f, lightLevel * gradient);
}
