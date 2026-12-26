#include <SFML/Graphics.hpp>
#include <algorithm>
#include <chrono>
#include <cstdlib>
#include <iostream>
#include <random>
#include <string>
#include "Simulation.h"
#include "Renderer.h"
#include "SelfTest.h"
#include "MulticellConfig.h"

namespace {

struct CliArgs {
	bool headless = false;
	bool selftest = false;
	bool bench = false;
	int ticks = 36000;
	unsigned int seed = MulticellConfig::SIMULATION_SEED;
	bool randomSeed = false;
	std::string csvPath;
	LightMode lightMode = LightMode::RadialCenter;
	float lightLevel = -1.0f; // negative = keep world default
	float mutationRate = -1.0f; // negative = keep config default
};

void printUsage(const char* argv0) {
	std::cout << "Usage: " << argv0 << " [options]\n"
		<< "  (no options)   launch the interactive SFML window\n"
		<< "  --headless     run --ticks fixed steps without a window, then exit\n"
		<< "  --selftest     run built-in correctness checks and exit\n"
		<< "  --bench        with --headless, report wall-clock timing per tick\n"
		<< "  --ticks N      number of fixed steps for --headless (default 36000)\n"
		<< "  --seed S       RNG seed, or 'random' for a random seed (default "
		<< MulticellConfig::SIMULATION_SEED << ")\n"
		<< "  --csv PATH     output CSV path (default: next to the exe)\n"
		<< "  --light-mode M  light distribution: uniform | radial | edge (default radial)\n"
		<< "  --light-level F ambient light intensity (default " << MulticellConfig::LIGHT_LEVEL << ")\n"
		<< "  --mutation-rate F per-gene mutation probability (default " << MulticellConfig::MUTATION_RATE << ")\n";
}

bool parseArgs(int argc, char* argv[], CliArgs& args) {
	for (int i = 1; i < argc; ++i) {
		const std::string arg = argv[i];
		auto nextValue = [&]() -> const char* {
			return (i + 1 < argc) ? argv[++i] : nullptr;
		};
		if (arg == "--headless") {
			args.headless = true;
		}
		else if (arg == "--selftest") {
			args.selftest = true;
		}
		else if (arg == "--bench") {
			args.bench = true;
		}
		else if (arg == "--ticks") {
			const char* value = nextValue();
			if (!value) return false;
			args.ticks = std::atoi(value);
		}
		else if (arg == "--seed") {
			const char* value = nextValue();
			if (!value) return false;
			if (std::string(value) == "random") {
				args.randomSeed = true;
			}
			else {
				args.seed = static_cast<unsigned int>(std::strtoul(value, nullptr, 10));
			}
		}
		else if (arg == "--csv") {
			const char* value = nextValue();
			if (!value) return false;
			args.csvPath = value;
		}
		else if (arg == "--light-mode") {
			const char* value = nextValue();
			if (!value) return false;
			const std::string mode = value;
			if (mode == "uniform") args.lightMode = LightMode::Uniform;
			else if (mode == "radial") args.lightMode = LightMode::RadialCenter;
			else if (mode == "edge") args.lightMode = LightMode::RadialEdge;
			else return false;
		}
		else if (arg == "--light-level") {
			const char* value = nextValue();
			if (!value) return false;
			args.lightLevel = std::strtof(value, nullptr);
		}
		else if (arg == "--mutation-rate") {
			const char* value = nextValue();
			if (!value) return false;
			args.mutationRate = std::strtof(value, nullptr);
		}
		else {
			return false;
		}
	}
	return args.ticks > 0;
}

void applyEnvironmentArgs(Simulation& simulation, const CliArgs& args) {
	simulation.getWorld().setLightMode(args.lightMode);
	if (args.lightLevel >= 0.0f) {
		simulation.getWorld().setLightLevel(args.lightLevel);
	}
	if (args.mutationRate >= 0.0f) {
		MulticellConfig::MUTATION_RATE = std::clamp(args.mutationRate, 0.0f, 1.0f);
	}
}

int runHeadless(const CliArgs& args, unsigned int seed) {
	Simulation simulation(1.0f, sf::Clock());
	simulation.startSim(seed, args.csvPath);
	applyEnvironmentArgs(simulation, args);

	const auto wallStart = std::chrono::steady_clock::now();
	for (int i = 0; i < args.ticks; ++i) {
		simulation.stepFixed();
	}
	const double wallSeconds = std::chrono::duration<double>(
		std::chrono::steady_clock::now() - wallStart).count();
	simulation.save();

	const MulticellStats stats = simulation.getStats();
	std::cout << "Headless run finished: " << args.ticks << " ticks ("
		<< simulation.getSimTime() << " sim-seconds)\n"
		<< "  organisms=" << stats.organismCount
		<< " cells=" << stats.totalCellCount
		<< " multicellular=" << stats.multicellularCount
		<< " births=" << stats.births
		<< " deaths=" << stats.deaths << "\n";
	if (args.bench) {
		std::cout << "  wall time: " << wallSeconds << " s ("
			<< (wallSeconds * 1000.0 / static_cast<double>(args.ticks)) << " ms/tick)\n";
	}
	return 0;
}

}

int main(int argc, char* argv[]) {
	CliArgs args;
	if (!parseArgs(argc, argv, args)) {
		printUsage(argv[0]);
		return 1;
	}

	if (args.selftest) {
		return SelfTest::runAll();
	}

	unsigned int seed = args.randomSeed ? std::random_device{}() : args.seed;
	if (args.randomSeed) {
		std::cout << "Random seed: " << seed << "\n";
	}
	if (args.headless || args.bench) {
		return runHeadless(args, seed);
	}

	sf::RenderWindow window(sf::VideoMode({ 800, 800 }), "Multicell Simulation");
	Simulation simulation(1.0f, sf::Clock());
	Renderer renderer(window, simulation);

	simulation.startSim(seed, args.csvPath);
	applyEnvironmentArgs(simulation, args);
	while (window.isOpen()) {
		while (const std::optional event = window.pollEvent()) {
			if (event->is<sf::Event::Closed>()) {
				window.close();
			}

			if (const auto* keyEvent = event->getIf<sf::Event::KeyPressed>()) {
				if (keyEvent->code == sf::Keyboard::Key::Space) {
					simulation.togglePause();
				}
				if (keyEvent->code == sf::Keyboard::Key::Up) {
					simulation.setTimeScale(simulation.getTimeScale() + 0.5f);
				}
				if (keyEvent->code == sf::Keyboard::Key::Down) {
					simulation.setTimeScale(simulation.getTimeScale() - 0.5f);
				}
				if (keyEvent->code == sf::Keyboard::Key::Escape) {
					window.close();
				}
				if (keyEvent->code == sf::Keyboard::Key::R) {
					simulation.startSim(seed, args.csvPath);
				}
				if (keyEvent->code == sf::Keyboard::Key::N) {
					seed = std::random_device{}();
					std::cout << "Random seed: " << seed << "\n";
					simulation.startSim(seed, args.csvPath);
				}
			}
		}

		simulation.update();
		renderer.render();
	}

	simulation.save();
	return 0;
}
