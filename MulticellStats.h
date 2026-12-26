#pragma once

struct MulticellStats {
	int organismCount = 0;
	int unicellularCount = 0;
	int multicellularCount = 0;
	int totalCellCount = 0;
	int foodCount = 0;

	int births = 0;
	int deaths = 0;

	float avgOrganismEnergy = 0.0f;
	float avgCellEnergy = 0.0f;

	// Energy flux over the last update interval.
	float energyProduced = 0.0f;
	float energyConsumed = 0.0f;
	float energyMetabolized = 0.0f;
	float avgCellsPerOrganism = 0.0f;
	int maxCellsPerOrganism = 0;

	float avgConsumerPct = 0.0f;
	float avgMotorPct = 0.0f;
	float avgProducerPct = 0.0f;
	float avgSensorPct = 0.0f;
	float avgStoragePct = 0.0f;

	float stdDevConsumerPct = 0.0f;
	float stdDevMotorPct = 0.0f;
	float stdDevProducerPct = 0.0f;
	float stdDevSensorPct = 0.0f;
	float stdDevStoragePct = 0.0f;

	float avgRadius = 0.0f;
	float avgSenseRange = 0.0f;
	float avgMetabolismRate = 0.0f;

	float stdDevRadius = 0.0f;
	float stdDevSenseRange = 0.0f;
	float stdDevMetabolismRate = 0.0f;

	// Mean number of blueprint cell slots per organism genome (Phase 4: >1).
	float avgGenomeCells = 0.0f;

	// Mean pairwise distance between organisms' normalized blueprint trait
	// vectors (primary slot). 0 when fewer than two organisms are alive.
	float genomeDiversity = 0.0f;
};
