#include "DataLogger.h"

const char* DataLogger::header() {
	return "time,organisms,unicellular,multicellular,cells,food,births,deaths,avg_organism_energy,avg_cell_energy,avg_cells_per_organism,max_cells_per_organism,"
		"avg_consumer_pct,stddev_consumer_pct,avg_motor_pct,stddev_motor_pct,avg_producer_pct,stddev_producer_pct,"
		"avg_sensor_pct,stddev_sensor_pct,avg_storage_pct,stddev_storage_pct,"
		"avg_radius,stddev_radius,avg_sense_range,stddev_sense_range,avg_metabolism_rate,stddev_metabolism_rate,avg_genome_cells,"
		"energy_produced,energy_consumed,energy_metabolized,genome_diversity,mutation_rate\n";
}

void DataLogger::writeRow(std::ostream& out, const SimSnapshot& snapshot) {
	out << snapshot.simTime << ','
		<< snapshot.organismCount << ','
		<< snapshot.unicellularCount << ','
		<< snapshot.multicellularCount << ','
		<< snapshot.totalCellCount << ','
		<< snapshot.foodCount << ','
		<< snapshot.births << ','
		<< snapshot.deaths << ','
		<< snapshot.avgOrganismEnergy << ','
		<< snapshot.avgCellEnergy << ','
		<< snapshot.avgCellsPerOrganism << ','
		<< snapshot.maxCellsPerOrganism << ','
		<< snapshot.avgConsumerPct << ','
		<< snapshot.stdDevConsumerPct << ','
		<< snapshot.avgMotorPct << ','
		<< snapshot.stdDevMotorPct << ','
		<< snapshot.avgProducerPct << ','
		<< snapshot.stdDevProducerPct << ','
		<< snapshot.avgSensorPct << ','
		<< snapshot.stdDevSensorPct << ','
		<< snapshot.avgStoragePct << ','
		<< snapshot.stdDevStoragePct << ','
		<< snapshot.avgRadius << ','
		<< snapshot.stdDevRadius << ','
		<< snapshot.avgSenseRange << ','
		<< snapshot.stdDevSenseRange << ','
		<< snapshot.avgMetabolismRate << ','
		<< snapshot.stdDevMetabolismRate << ','
		<< snapshot.avgGenomeCells << ','
		<< snapshot.energyProduced << ','
		<< snapshot.energyConsumed << ','
		<< snapshot.energyMetabolized << ','
		<< snapshot.genomeDiversity << ','
		<< snapshot.mutationRate << '\n';
}

void DataLogger::open(const std::string& filename) {
	file.close();
	file.open(filename, std::ios::out | std::ios::trunc);
	if (file.is_open()) {
		file << header();
		file.flush();
	}
}

void DataLogger::logSnapshot(const SimSnapshot& snapshot) {
	if (file.is_open()) {
		writeRow(file, snapshot);
		file.flush();
	}
	else {
		snapshots.push_back(snapshot);
	}
}

void DataLogger::save(const std::string& filename) {
	if (file.is_open()) {
		file.flush();
		file.close();
		return;
	}

	std::ofstream out(filename, std::ios::out | std::ios::trunc);
	if (!out.is_open()) {
		return;
	}
	out << header();
	for (const auto& snapshot : snapshots) {
		writeRow(out, snapshot);
	}
	out.close();
}
