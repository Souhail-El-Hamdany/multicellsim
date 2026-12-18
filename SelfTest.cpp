#include "SelfTest.h"

#include "Cell.h"
#include "Organism.h"
#include "Simulation.h"
#include "SpatialGrid.h"
#include "World.h"

#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <memory>
#include <string>
#include <vector>

namespace {

int failures = 0;

void check(bool condition, const std::string& name) {
	std::cout << (condition ? "PASS  " : "FAIL  ") << name << std::endl;
	if (!condition) {
		++failures;
	}
}

float toroidalDistanceSquared(sf::Vector2f a, sf::Vector2f b, float width, float height) {
	float dx = std::fabs(a.x - b.x);
	dx = std::min(dx, width - dx);
	float dy = std::fabs(a.y - b.y);
	dy = std::min(dy, height - dy);
	return dx * dx + dy * dy;
}

std::unique_ptr<Organism> makeOrganism(sf::Vector2f position) {
	auto organism = std::make_unique<Organism>(position);
	organism->addCell(std::make_unique<Cell>(sf::Vector2f(0.0f, 0.0f), 3.0f, sf::Color::Green));
	return organism;
}

Organism* bruteNearest(const std::vector<std::unique_ptr<Organism>>& organisms,
	sf::Vector2f position, float maxDistance, float width, float height) {
	Organism* best = nullptr;
	float bestDistanceSquared = maxDistance * maxDistance;
	for (const auto& organism : organisms) {
		if (!organism->isAlive()) {
			continue;
		}
		const float distanceSquared = toroidalDistanceSquared(position, organism->getPosition(), width, height);
		if (distanceSquared < bestDistanceSquared) {
			bestDistanceSquared = distanceSquared;
			best = organism.get();
		}
	}
	return best;
}

int gridMismatches(const std::vector<std::unique_ptr<Organism>>& organisms,
	const SpatialGrid<Organism>& grid, sf::Vector2f position, float radius,
	float width, float height) {
	Organism* expected = bruteNearest(organisms, position, radius, width, height);
	Organism* actual = grid.nearest(position, radius);
	if (expected == nullptr) {
		return actual == nullptr ? 0 : 1;
	}
	if (actual == nullptr) {
		return 1;
	}
	const float expectedDistance = toroidalDistanceSquared(position, expected->getPosition(), width, height);
	const float actualDistance = toroidalDistanceSquared(position, actual->getPosition(), width, height);
	return std::fabs(expectedDistance - actualDistance) < 0.001f ? 0 : 1;
}

void testSpatialGrid() {
	std::cout << "-- SpatialGrid organism queries --" << std::endl;
	constexpr float width = 800.0f;
	constexpr float height = 800.0f;
	constexpr float cellSize = 100.0f;

	std::vector<std::unique_ptr<Organism>> organisms;
	organisms.push_back(makeOrganism(sf::Vector2f(795.0f, 795.0f)));
	organisms.push_back(makeOrganism(sf::Vector2f(2.0f, 2.0f)));
	organisms.push_back(makeOrganism(sf::Vector2f(799.0f, 1.0f)));
	organisms.push_back(makeOrganism(sf::Vector2f(1.0f, 799.0f)));
	organisms.push_back(makeOrganism(sf::Vector2f(400.0f, 400.0f)));

	SpatialGrid<Organism> grid(width, height, cellSize);
	grid.rebuildGrid(organisms);

	check(gridMismatches(organisms, grid, sf::Vector2f(1.0f, 1.0f), 150.0f, width, height) == 0,
		"grid: wrapped corner query matches brute force");
	check(grid.nearest(sf::Vector2f(400.0f, 400.0f), 0.001f) == organisms[4].get(),
		"grid: occupant found at tiny radius");
	check(grid.nearest(sf::Vector2f(50.0f, 50.0f), 0.5f) == nullptr,
		"grid: empty radius returns nullptr");

	organisms[0]->die();
	organisms[1]->die();
	check(gridMismatches(organisms, grid, sf::Vector2f(1.0f, 1.0f), 150.0f, width, height) == 0,
		"grid: dead organisms skipped without rebuild");
}

void testWorldLifecycle() {
	std::cout << "-- World deferred lifecycle --" << std::endl;
	World world(800.0f, 800.0f);
	world.reset(123u);
	world.populate();

	world.queueOrganismForAddition(makeOrganism(sf::Vector2f(100.0f, 100.0f)));
	world.update(1.0f / 60.0f);
	MulticellStats stats = world.getStats();
	check(stats.organismCount == 1 && stats.births == 1 && stats.totalCellCount == 1,
		"world: queued addition appears after update");

	Organism* organism = world.getOrganisms().front().get();
	world.queueOrganismForRemoval(organism);
	world.update(1.0f / 60.0f);
	stats = world.getStats();
	check(stats.organismCount == 0 && stats.deaths == 1,
		"world: queued removal disappears after update");

	world.queueOrganismForAddition(makeOrganism(sf::Vector2f(200.0f, 200.0f)));
	world.update(1.0f / 60.0f);
	world.getOrganisms().front()->die();
	world.update(1.0f / 60.0f);
	stats = world.getStats();
	check(stats.organismCount == 0 && stats.deaths == 2,
		"world: dead organism swept after update");
}

void testDeterministicRandom() {
	std::cout << "-- Deterministic world RNG --" << std::endl;
	World first(800.0f, 800.0f);
	World second(800.0f, 800.0f);
	first.reset(456u);
	second.reset(456u);

	const sf::Vector2f a = first.randomPosition();
	const sf::Vector2f b = second.randomPosition();
	check(a.x == b.x && a.y == b.y, "world: same seed produces same random position");
}

void testDataLogger() {
	std::cout << "-- CSV data logger --" << std::endl;
	const std::string path = "multicellsim_selftest.csv";
	DataLogger logger;
	logger.open(path);

	SimSnapshot snapshot;
	snapshot.simTime = 1.0f;
	snapshot.organismCount = 2;
	snapshot.unicellularCount = 1;
	snapshot.multicellularCount = 1;
	snapshot.totalCellCount = 3;
	snapshot.births = 1;
	snapshot.deaths = 0;
	snapshot.avgOrganismEnergy = 12.5f;
	snapshot.avgCellEnergy = 8.0f;
	snapshot.avgCellsPerOrganism = 1.5f;
	snapshot.maxCellsPerOrganism = 2;
	logger.logSnapshot(snapshot);
	logger.save(path);

	std::ifstream input(path);
	std::string contents((std::istreambuf_iterator<char>(input)), std::istreambuf_iterator<char>());
	check(contents.find("time,organisms") != std::string::npos && contents.find("1,2,1,1,3") != std::string::npos,
		"logger: CSV header and row written");
	input.close();
	std::filesystem::remove(path);
}

void testSimulationFixedStep() {
	std::cout << "-- Simulation fixed-step shell --" << std::endl;
	const std::string path = "multicellsim_selftest_sim.csv";
	Simulation simulation(1.0f, sf::Clock());
	simulation.startSim(99u, path);

	for (int i = 0; i < 10; ++i) {
		simulation.stepFixed();
	}
	const MulticellStats stats = simulation.getStats();
	check(std::fabs(simulation.getSimTime() - 10.0f / 60.0f) < 0.0001f,
		"simulation: fixed timestep advances sim time");
	check(stats.organismCount == 0 && stats.totalCellCount == 0,
		"simulation: empty world remains stable");
	simulation.save();
	std::filesystem::remove(path);
}

}

namespace SelfTest {

int runAll() {
	std::cout << "=== MulticellSim self-test ===\n";
	testSpatialGrid();
	testWorldLifecycle();
	testDeterministicRandom();
	testDataLogger();
	testSimulationFixedStep();
	std::cout << "===============================\n";
	if (failures == 0) {
		std::cout << "SELFTEST PASSED\n";
		return 0;
	}
	std::cout << "SELFTEST FAILED (" << failures << " failure(s))\n";
	return 1;
}

}
