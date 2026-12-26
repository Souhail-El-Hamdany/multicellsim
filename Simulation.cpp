#include "Simulation.h"
#include "MulticellConfig.h"

#include <iostream>
#include <string>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
	std::string logFilePath() {
#ifdef _WIN32
		char exePath[MAX_PATH];
		if (GetModuleFileNameA(nullptr, exePath, MAX_PATH) > 0) {
			std::string directory(exePath);
			directory = directory.substr(0, directory.find_last_of("\\/"));
			return directory + "\\" + MulticellConfig::DATA_LOG_FILE;
		}
#endif
		return MulticellConfig::DATA_LOG_FILE;
	}
}

Simulation::Simulation(float timeScale, sf::Clock clock)
	: world(MulticellConfig::WORLD_WIDTH, MulticellConfig::WORLD_HEIGHT),
	timeScale(timeScale), clock(clock), logger() {
}

void Simulation::stepFixed() {
	simTime += fixedTimestep;
	world.update(fixedTimestep);

	if (simTime - lastLogTime >= MulticellConfig::LOG_INTERVAL_SECONDS) {
		lastLogTime = simTime;
		const MulticellStats stats = world.getStats();
		SimSnapshot snapshot;
		snapshot.simTime = simTime;
		snapshot.organismCount = stats.organismCount;
		snapshot.unicellularCount = stats.unicellularCount;
		snapshot.multicellularCount = stats.multicellularCount;
		snapshot.totalCellCount = stats.totalCellCount;
		snapshot.foodCount = stats.foodCount;
		snapshot.births = stats.births;
		snapshot.deaths = stats.deaths;
		snapshot.avgOrganismEnergy = stats.avgOrganismEnergy;
		snapshot.avgCellEnergy = stats.avgCellEnergy;
		snapshot.avgCellsPerOrganism = stats.avgCellsPerOrganism;
		snapshot.maxCellsPerOrganism = stats.maxCellsPerOrganism;
		snapshot.avgConsumerPct = stats.avgConsumerPct;
		snapshot.avgMotorPct = stats.avgMotorPct;
		snapshot.avgProducerPct = stats.avgProducerPct;
		snapshot.avgSensorPct = stats.avgSensorPct;
		snapshot.avgStoragePct = stats.avgStoragePct;
		snapshot.stdDevConsumerPct = stats.stdDevConsumerPct;
		snapshot.stdDevMotorPct = stats.stdDevMotorPct;
		snapshot.stdDevProducerPct = stats.stdDevProducerPct;
		snapshot.stdDevSensorPct = stats.stdDevSensorPct;
		snapshot.stdDevStoragePct = stats.stdDevStoragePct;
		snapshot.avgRadius = stats.avgRadius;
		snapshot.avgSenseRange = stats.avgSenseRange;
		snapshot.avgMetabolismRate = stats.avgMetabolismRate;
		snapshot.stdDevRadius = stats.stdDevRadius;
		snapshot.stdDevSenseRange = stats.stdDevSenseRange;
		snapshot.stdDevMetabolismRate = stats.stdDevMetabolismRate;
		snapshot.avgGenomeCells = stats.avgGenomeCells;
		snapshot.genomeDiversity = stats.genomeDiversity;
		snapshot.mutationRate = MulticellConfig::MUTATION_RATE;
		snapshot.energyProduced = stats.energyProduced;
		snapshot.energyConsumed = stats.energyConsumed;
		snapshot.energyMetabolized = stats.energyMetabolized;
		logger.logSnapshot(snapshot);
		world.resetEnergyFlux();
	}
}

void Simulation::update() {
	const float frameTime = clock.restart().asSeconds();
	accumulator += frameTime * timeScale;

	if (accumulator > maxAccumulator) {
		accumulator = maxAccumulator;
	}

	while (accumulator >= fixedTimestep) {
		accumulator -= fixedTimestep;
		if (isRunning) {
			stepFixed();
		}
	}
}

void Simulation::setTimeScale(float scale) {
	timeScale = scale;
}

void Simulation::togglePause() {
	isRunning = !isRunning;
}

void Simulation::startSim() {
	startSim(MulticellConfig::SIMULATION_SEED, "");
}

void Simulation::startSim(unsigned int seed, const std::string& csvPath) {
	simTime = 0.0f;
	lastLogTime = 0.0f;
	accumulator = 0.0f;
	activeCsvPath = csvPath;
	logger = DataLogger{};
	logger.open(csvPath.empty() ? logFilePath() : csvPath);
	world.reset(seed);
	world.populate();
}

MulticellStats Simulation::getStats() const {
	return world.getStats();
}

void Simulation::save() {
	const std::string path = activeCsvPath.empty() ? logFilePath() : activeCsvPath;
	logger.save(path);
	std::cout << "Data saved to " << path << std::endl;
}
