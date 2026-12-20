#pragma once

#include <string>

namespace MulticellConfig {
	inline const std::string DATA_LOG_FILE = "multicell_data.csv";

	inline constexpr float WORLD_WIDTH = 800.0f;
	inline constexpr float WORLD_HEIGHT = 800.0f;
	inline constexpr unsigned int SIMULATION_SEED = 1u;
	inline constexpr float LOG_INTERVAL_SECONDS = 1.0f;
	inline constexpr float GRID_CELL_SIZE = 100.0f;

	inline constexpr int TARGET_FOOD_COUNT = 100;
	inline constexpr float FOOD_ENERGY = 10.0f;
	inline constexpr float FOOD_RADIUS = 2.0f;
	inline constexpr int INITIAL_CREATURE_COUNT = 10;

	inline constexpr float CELL_RADIUS = 4.0f;
	inline constexpr float INITIAL_CELL_ENERGY = 20.0f;
	inline constexpr float CELL_MAX_ENERGY = 100.0f;
	inline constexpr float CELL_SENSE_RANGE = 120.0f;
	inline constexpr float CELL_FIELD_OF_VIEW = 6.2831853f; // full circle until specialization exists
	inline constexpr float MOVEMENT_SPEED = 80.0f;
	inline constexpr float WANDER_SPEED = 12.0f;

	inline constexpr float CELL_METABOLISM_RATE = 0.5f; // energy per second per alive cell
	inline constexpr float MAX_AGE_SECONDS = 100.0f;

	inline constexpr float REPRODUCTION_COST = 50.0f;
	inline constexpr float REPRODUCTION_ENERGY_THRESHOLD = 75.0f;
	inline constexpr float REPRODUCTION_RADIUS = 10.0f;
	inline constexpr float MIN_SPAWN_DISTANCE = 8.0f;
	inline constexpr float OFFSPRING_ENERGY = 20.0f;
	inline constexpr int MAX_POPULATION = 100;
	inline constexpr float REPRODUCTION_COOLDOWN = 5.0f;
}
