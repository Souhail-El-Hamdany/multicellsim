#pragma once

#include <string>

namespace MulticellConfig {
	inline const std::string DATA_LOG_FILE = "multicell_data.csv";

	inline constexpr float WORLD_WIDTH = 800.0f;
	inline constexpr float WORLD_HEIGHT = 800.0f;
	inline constexpr unsigned int SIMULATION_SEED = 1u;
	inline constexpr float LOG_INTERVAL_SECONDS = 1.0f;
	inline constexpr float GRID_CELL_SIZE = 100.0f;
}
