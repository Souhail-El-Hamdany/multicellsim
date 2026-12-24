# Architecture

## Source map

| Component | Responsibility |
|---|---|
| `main.cpp` | CLI parsing, SFML loop, and headless execution |
| `Simulation` | fixed-timestep shell, pause/time scale, logging cadence |
| `World` | entities, spatial grids, RNG, lifecycle queues, boundaries, light |
| `Organism` | cells, sensing, movement, metabolism, reproduction |
| `Cell` | local position, energy, traits, sensing, and forces |
| `Genome` / `CellTraits` | inherited traits and mutation |
| `SpatialGrid` | toroidal neighborhood lookup |
| `Renderer` | read-only SFML visualization |
| `DataLogger` / `SimSnapshot` | CSV output |
| `MulticellConfig.h` | tuning constants |
| `SelfTest.cpp` | built-in correctness checks |

## Tick flow

1. `main` starts `Simulation`.
2. `Simulation::stepFixed()` advances `simTime` and calls `World::update()`.
3. `World` processes deferred lifecycle queues.
4. Organisms update sensing, movement, metabolism, production, mortality, and reproduction.
5. `Simulation` collects `MulticellStats` and logs a snapshot.

## Determinism

The world owns an `std::mt19937` seeded at reset. Seeded runs should repeat random positions and founder genomes. Deterministic experiments should record seed, tick count, configuration, executable revision, and CSV path.

## Deferred lifecycle

Organisms and food are removed through queues rather than erased while an update may still hold pointers. This also prevents dangling `Food*` targets while consumers are seeking them.

## Spatial behavior

`SpatialGrid` supports toroidal neighborhood queries. `Utils.h` provides wrapped delta and distance helpers.
