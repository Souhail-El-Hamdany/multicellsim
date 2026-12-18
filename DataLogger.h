#pragma once

#include "SimSnapshot.h"

#include <fstream>
#include <string>
#include <vector>

class DataLogger {
private:
	std::vector<SimSnapshot> snapshots;
	std::ofstream file;

	static const char* header();
	static void writeRow(std::ostream& out, const SimSnapshot& snapshot);

public:
	void open(const std::string& filename);
	void logSnapshot(const SimSnapshot& snapshot);
	void save(const std::string& filename);
};
