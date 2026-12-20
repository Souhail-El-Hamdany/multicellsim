# MulticellSim

MulticellSim is a C++20 / SFML evolutionary simulation workspace. The long-term goal is to study whether multicellular organization can emerge from unicellular organisms through inheritance, variation, mutation, environmental pressure, and selection — not by hard-coding multicellular body plans.

The current build is an experimental foundation plus a working unicellular survival loop: organisms sense food, move, eat, metabolize, starve or age out, and reproduce asexually when they have enough energy. It is intentionally incomplete: mutation, inheritance beyond cloning, adhesion, specialization, and organism-level movement mechanics are still being built in phases.

## Vision

The simulation starts with simple one-cell organisms and gradually introduces mechanisms that could make multicellularity possible:

- Unicellular organisms with energy, food, movement, reproduction, inheritance, and mutation.
- Heritable traits that can scale toward developmental genomes.
- Cell division and adhesion that may produce stable or unstable aggregates.
- Functional specialization such as consumers, producers, storage cells, sensors, and motor cells.
- Controlled experiments to measure whether cooperation and multicellular organization actually provide an evolutionary advantage.

Multicellularity is a possible emergent outcome, not a guaranteed result and not a starting condition.

## Current state

Implemented foundation:

- Fixed-timestep `Simulation` shell with pause, time scale, restart, headless mode, benchmarking, seed control, and CSV logging.
- Deterministic `World` RNG and lifecycle queues for organism/food addition and removal.
- Toroidal world boundaries and toroidal spatial-grid queries.
- `Organism` containing `Cell` entities. Cells store organism-local polar coordinates plus a cached world position.
- Discrete `Food` entities with finite energy.
- Unicellular food behavior: cells sense food through the spatial grid, organisms move toward detected food, and food energy is transferred on contact.
- Metabolism, starvation, and old-age mortality: cells burn energy over time, organisms die at zero energy or `MAX_AGE_SECONDS`, and dead organisms are swept by world queues.
- Asexual reproduction: high-energy organisms pay `REPRODUCTION_COST`, respect cooldown/population limits, and queue a cloned-genome offspring near the parent with `OFFSPRING_ENERGY`.
- Basic stats/snapshots and CSV output for organism/cell/food counts, births/deaths, and energy averages.
- SFML renderer for organisms, cells, and food.
- Built-in self-tests for spatial queries, lifecycle, determinism, CSV logging, fixed-step timing, food determinism/consumption, metabolism/mortality, and reproduction.

Current biological scope is deliberately narrow:

- Organisms are unicellular: one `Organism` with one `Cell`.
- Cells have placeholder sense range/FOV plumbing. The default FOV is effectively full-circle so sensing does not block food seeking.
- Metabolism drains cell energy every tick; organisms die from starvation at zero energy or from `MAX_AGE_SECONDS`.
- Reproduction is seed-deterministic asexual cloning: the child copies the parent `Genome` placeholder, is paid for by the parent, and receives no mutation yet.
- There is no mutation, adhesion, differentiation, light/producer mechanics, storage specialization, or motor-force model yet.

## Project layout

- `Simulation.h/.cpp` — fixed-step loop, logging cadence, CLI-facing simulation state.
- `World.h/.cpp` — owns organisms, food, spatial grids, RNG, queues, boundaries, stats.
- `Organism.h/.cpp` — owns cells, movement target state, food seeking, toroidal movement, metabolism, consumption, and reproduction.
- `Cell.h/.cpp` — local polar placement, world position cache, radius, energy, metabolism, sensing/FOV helpers.
- `Food.h/.cpp` — passive food particle.
- `Genome.h` — placeholder inheritable trait struct cloned by offspring.
- `SpatialGrid.h` — generic toroidal uniform grid for neighborhood queries.
- `Utils.h` — `Vec2`, polar/Cartesian conversion, toroidal delta/distance helpers.
- `MulticellConfig.h` — world, food, cell, sensing, movement, metabolism, mortality, reproduction, and logging constants.
- `Renderer.h/.cpp` — read-only SFML visualization.
- `DataLogger.h/.cpp`, `SimSnapshot.h`, `MulticellStats.h` — CSV/stat schema.
- `SelfTest.cpp` — correctness checks run with `--selftest`.
- `main.cpp` — CLI and interactive window.

## Build and run

Requirements:

- Windows with Visual Studio MSBuild.
- SFML headers/libs made available through the repository’s `Directory.Build.props` setup.
- Matching SFML debug DLLs copied into `x64\Debug` for local runs.

Build:

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" MulticellSim.slnx -p:Configuration=Debug -p:Platform=x64 -m
```

Interactive window:

```powershell
.\x64\Debug\MulticellSim.exe
```

Controls:

- `Space` — pause/resume
- `Up` / `Down` — increase/decrease time scale
- `R` — restart with the same seed
- `N` — restart with a new random seed
- `Esc` — close

Self-test:

```powershell
.\x64\Debug\MulticellSim.exe --selftest
```

Headless experiment run:

```powershell
.\x64\Debug\MulticellSim.exe --headless --bench --ticks 36000 --seed 7 --csv run_seed7.csv
```

Useful CLI options:

- `--headless` — run fixed steps without opening a window.
- `--selftest` — run built-in checks and exit.
- `--bench` — with `--headless`, report wall time and ms/tick.
- `--ticks N` — number of fixed steps.
- `--seed S` — deterministic seed, or `random`.
- `--csv PATH` — CSV output path.

CSV columns currently logged:

```text
time, organisms, unicellular, multicellular, cells, food, births, deaths,
avg_organism_energy, avg_cell_energy, avg_cells_per_organism, max_cells_per_organism
```

## Roadmap

The implementation is organized into research phases. Each phase should establish a measurable baseline before adding more complexity.

- Phase 1 — Unicellular baseline: food, movement, metabolism, mortality, and asexual reproduction are implemented; remaining work is inheritance/mutation, population/genome stats, and baseline experiments.
- Phase 2 — Environmental energy sources: food distribution experiments and producer/light mechanics.
- Phase 3 — Genetic architecture: scalable genome representation and mutation/crossover strategy.
- Phase 4 — Cell division and adhesion: cellular aggregates, attachment rules, stability.
- Phase 5 — Energy storage and cooperation: storage cells and energy transfer.
- Phase 6 — Sensor cells: directional FOV/range sensing integrated with spatial queries.
- Phase 7 — Motor cells and organism movement: centripetal motor-force model, translation/rotation, internal vs external forces.
- Phase 8 — Specialization and differentiation: developmental rules and costs/benefits of specialization.
- Phase 9 — Emergent multicellularity experiments: controlled comparisons across adhesion, resources, mutation, reproduction, and specialization.
- Phase 10 — Advanced extensions: signaling, neural/distributed coordination, and richer environmental interactions after the baseline is stable.

## Experimental methodology

For each major mechanism, the intended workflow is:

1. State a testable hypothesis.
2. Define a control run.
3. Change one independent variable.
4. Measure dependent outcomes across multiple seeds.
5. Record population, cell counts, energy flows, births/deaths, trait distributions, stability, and runtime.
6. Distinguish observations from interpretation.

Do not claim multicellularity or cooperation has emerged from a single run.
