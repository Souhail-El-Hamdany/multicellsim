#pragma once

#include "Organism.h"
#include "MulticellStats.h"

#include <SFML/Graphics.hpp>
#include <memory>
#include <random>
#include <unordered_set>
#include <vector>

class World {
private:
	float width;
	float height;
	unsigned int seed;
	std::mt19937 rng;

	std::vector<std::unique_ptr<Organism>> organisms;
	std::vector<std::unique_ptr<Organism>> pendingAdditions;
	std::unordered_set<Organism*> pendingRemovals;

	int births = 0;
	int deaths = 0;

	void processQueues();

public:
	World(float width, float height);

	void reset(unsigned int newSeed);
	void setSeed(unsigned int newSeed);
	unsigned int getSeed() const { return seed; }

	std::mt19937& getRng() { return rng; }
	sf::Vector2f randomPosition();

	void update(float deltaTime);
	void populate();

	void addOrganism(std::unique_ptr<Organism> organism);
	void queueOrganismForAddition(std::unique_ptr<Organism> organism);
	void queueOrganismForRemoval(Organism* organism);

	const std::vector<std::unique_ptr<Organism>>& getOrganisms() const { return organisms; }
	MulticellStats getStats() const;
};
