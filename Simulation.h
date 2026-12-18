#pragma once

#include "World.h"
#include "DataLogger.h"

#include <SFML/System/Time.hpp>
#include <string>

class Simulation {
private:
	World world;
	DataLogger logger;

	sf::Clock clock;

	bool isRunning = true;
	float accumulator = 0.0f;
	const float fixedTimestep = 1.0f / 60.0f;
	const float maxAccumulator = 0.25f;
	float simTime = 0.0f;
	float lastLogTime = 0.0f;
	float timeScale;
	std::string activeCsvPath;

public:
	Simulation(float timeScale, sf::Clock clock);

	void save();
	void startSim();
	void startSim(unsigned int seed, const std::string& csvPath);
	void update();
	void stepFixed();

	float getSimTime() const { return simTime; }
	float getFixedTimestep() const { return fixedTimestep; }
	void setTimeScale(float scale);
	float getTimeScale() const { return timeScale; }
	void togglePause();
	bool isPaused() const { return !isRunning; }

	MulticellStats getStats() const;
	World& getWorld() { return world; }
	const World& getWorld() const { return world; }
};
