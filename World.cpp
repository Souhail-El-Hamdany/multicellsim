#include "World.h"
#include "MulticellConfig.h"

#include <algorithm>

World::World(float width, float height)
	: width(width), height(height), seed(MulticellConfig::SIMULATION_SEED), rng(seed) {
}

void World::reset(unsigned int newSeed) {
	organisms.clear();
	pendingAdditions.clear();
	pendingRemovals.clear();
	births = 0;
	deaths = 0;
	setSeed(newSeed);
}

void World::setSeed(unsigned int newSeed) {
	seed = newSeed;
	rng.seed(newSeed);
}

sf::Vector2f World::randomPosition() {
	std::uniform_real_distribution<float> xDist(0.0f, width);
	std::uniform_real_distribution<float> yDist(0.0f, height);
	return sf::Vector2f(xDist(rng), yDist(rng));
}

void World::update(float deltaTime) {
	for (const auto& organism : organisms) {
		if (organism->isAlive()) {
			organism->update(deltaTime, *this);
		}
	}
	processQueues();
}

void World::populate() {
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

	const size_t before = organisms.size();
	organisms.erase(std::remove_if(organisms.begin(), organisms.end(),
		[this](const auto& organism) {
			return !organism || !organism->isAlive() || pendingRemovals.count(organism.get()) > 0;
		}), organisms.end());
	deaths += static_cast<int>(before - organisms.size());
	pendingRemovals.clear();
}

MulticellStats World::getStats() const {
	MulticellStats stats;
	stats.births = births;
	stats.deaths = deaths;

	float totalOrganismEnergy = 0.0f;
	float totalCellEnergy = 0.0f;

	for (const auto& organism : organisms) {
		if (!organism->isAlive()) {
			continue;
		}

		const int cellCount = static_cast<int>(organism->getCellCount());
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
			totalCellEnergy += cell->getEnergy();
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
