# MulticellSim

MulticellSim is a C++20 / SFML evolutionary simulation workspace. The long-term goal is to study whether multicellular organization can emerge from unicellular organisms through inheritance, variation, mutation, environmental pressure, and selection — not by hard-coding multicellular body plans.

The current build is an experimental foundation plus a working unicellular survival loop: organisms sense food, move, eat, metabolize, starve or age out, and reproduce asexually when they have enough energy. Heritable cell traits now mutate each generation, and the renderer draws each cell's vision cone. It is intentionally incomplete: adhesion, specialization mechanics, and organism-level movement are still being built in phases.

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
- Asexual reproduction: high-energy organisms pay `REPRODUCTION_COST`, respect cooldown/population limits, and queue an offspring near the parent with `OFFSPRING_ENERGY`.
- Heritable `CellTraits` (radius, ability specialization percentages, sense range, FOV, metabolism rate) carried in `Genome` and mutated on every reproduction; ability percentages renormalize to sum to 100.
- Ability gating: `consumerPct` controls whether a cell can eat, `sensorPct` controls whether it can sense food, and `metabolismRate` scales energy burn.
- Vision-cone rendering: each cell draws a translucent FOV/range cone aligned to its heading (synced to organism orientation).
- Food particles use deferred erasure: dead food remains allocated for one extra tick so organisms holding raw `Food*` targets can observe `isAlive() == false` before the object is freed (fixes an intermittent use-after-free crash/hang).
- Basic stats/snapshots and CSV output for organism/cell/food counts, births/deaths, energy averages, and per-ability trait means/stddevs across the cell population.
- SFML renderer for organisms, cells, food, and per-cell vision cones.
- Built-in self-tests for spatial queries, lifecycle, determinism, CSV logging, fixed-step timing, food determinism/consumption, metabolism/mortality, reproduction, and genome traits/mutation.

Current biological scope is deliberately narrow:

- Organisms are unicellular: one `Organism` with one `Cell`.
- Cells carry heritable traits: radius, consumer/producer/storage/sensor/motor percentages, sense range, FOV, and metabolism rate. Percentages gate abilities (`consumerPct` → eating, `sensorPct` → food sensing) but producer/storage/motor abilities are not mechanically implemented yet.
- FOV is derived during mutation from sense range weighted by `sensorPct` (inversely proportional, clamped to a valid cone); founders start with effectively full-circle vision.
- Metabolism drains cell energy every tick at the cell's trait rate; organisms die from starvation at zero energy or from `MAX_AGE_SECONDS`.
- Reproduction is seed-deterministic asexual reproduction with mutation: the child inherits a mutated copy of the parent's `Genome`, pays nothing itself, and the parent pays `REPRODUCTION_COST`.
- There is no adhesion, differentiation, light/producer mechanics, storage specialization, or motor-force model yet.

## Project layout

- `Simulation.h/.cpp` — fixed-step loop, logging cadence, CLI-facing simulation state.
- `World.h/.cpp` — owns organisms, food, spatial grids, RNG, queues, boundaries, stats.
- `Organism.h/.cpp` — owns cells, movement target state, food seeking, toroidal movement, metabolism, consumption, and reproduction.
- `Cell.h/.cpp` — local polar placement, world position cache, radius, energy, metabolism, sensing/FOV helpers.
- `Food.h/.cpp` — passive food particle.
- `Genome.h` — `Genome` holding a `CellTraits` struct (ability percentages, senses, metabolism) with `mutateCellTraits`; cloned-and-mutated by offspring.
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
avg_organism_energy, avg_cell_energy, avg_cells_per_organism, max_cells_per_organism,
avg_consumer_pct, stddev_consumer_pct, avg_motor_pct, stddev_motor_pct,
avg_producer_pct, stddev_producer_pct, avg_sensor_pct, stddev_sensor_pct,
avg_storage_pct, stddev_storage_pct
```

## Roadmap

The implementation is organized into research phases. Each phase should establish a measurable baseline before adding more complexity.

- Phase 1 — Unicellular baseline: food, movement, metabolism, mortality, asexual reproduction, heritable traits, mutation, trait statistics, and a 10-seed baseline experiment are done; parameter tuning continues.
- Phase 2 — Environmental energy sources: food distribution experiments and producer/light mechanics.
- Phase 3 — Genetic architecture: scalable genome representation and mutation/crossover strategy.
- Phase 4 — Cell division and adhesion: cellular aggregates, attachment rules, stability.
- Phase 5 — Energy storage and cooperation: storage cells and energy transfer.
- Phase 6 — Sensor cells: directional FOV/range sensing integrated with spatial queries.
- Phase 7 — Motor cells and organism movement: centripetal motor-force model, translation/rotation, internal vs external forces.
- Phase 8 — Specialization and differentiation: developmental rules and costs/benefits of specialization.
- Phase 9 — Emergent multicellularity experiments: controlled comparisons across adhesion, resources, mutation, reproduction, and specialization.
- Phase 10 — Advanced extensions: signaling, neural/distributed coordination, and richer environmental interactions after the baseline is stable.

## Baseline experiment results (Phase 1.7)

Setup: 10 independent seeds (1–10), 36,000 fixed ticks each (≈600 sim-seconds), default `MulticellConfig` parameters, headless runs. Raw CSVs are kept out of the repo (`exp/` is git-ignored).

| seed | peak org | final org | extinct at (sim-s) | births | deaths | avg consumer % | avg sensor % | stddev consumer | avg energy |
|------|---------:|----------:|-------------------:|-------:|-------:|---------------:|-------------:|----------------:|-----------:|
| 1    | 100 | 100 | —     | 1191 | 1101 | 26.8 | 55.8 | 10.6 | 49.9 |
| 2    | 100 | 0   | 184   | 199  | 209  | 38.6 | 45.8 | 7.0  | 26.3 |
| 3    | 100 | 0   | 187   | 199  | 209  | 41.4 | 45.6 | 7.0  | 28.6 |
| 4    | 100 | 0   | 197   | 232  | 242  | 38.9 | 45.4 | 7.3  | 26.0 |
| 5    | 100 | 100 | —     | 1190 | 1100 | 27.5 | 54.7 | 10.0 | 55.6 |
| 6    | 100 | 0   | 304   | 324  | 334  | 30.8 | 50.2 | 6.1  | 34.5 |
| 7    | 100 | 100 | —     | 1190 | 1100 | 25.6 | 55.6 | 11.6 | 56.6 |
| 8    | 100 | 99  | —     | 1182 | 1093 | 25.8 | 55.6 | 11.0 | 53.0 |
| 9    | 100 | 0   | 413   | 606  | 616  | 21.8 | 57.1 | 8.0  | 29.5 |
| 10   | 100 | 100 | —     | 1192 | 1102 | 24.7 | 57.0 | 11.8 | 54.3 |

Observations (not conclusions):

- Every run reaches `MAX_POPULATION` (100) early; the baseline is not food-limited at this scale.
- The outcome is bimodal: 5/10 seeds persist at the cap through t=600s, while 5/10 go extinct between t≈184–413s after a prolonged decline.
- Surviving populations drift toward **lower `consumerPct` (~25%) and higher `sensorPct` (~56%)** from the 50/50 founder traits — counterintuitive, since partial food intake (`consumeFood` scales by `consumerPct`) may let one food item feed a cell repeatedly.
- Surviving populations show roughly **double the trait stddev** (~10–14 vs ~6–8) of extinct ones at comparable times — consistent with mutation-driven diversity correlating with persistence, but causation is not established.
- Surviving populations sustain ~50–57 mean organism energy vs ~26–35 in declining ones.
- Running these experiments exposed an intermittent use-after-free (dangling `Food*` targets) that could hang or crash headless runs; it is fixed by deferring dead-food erasure one tick. All post-fix runs completed without incident.

Open tuning questions for the next iteration: whether `REPRODUCTION_COST`/`REPRODUCTION_ENERGY_THRESHOLD` relative to food income drives the extinction mode, and whether the consumer/sensor drift is adaptive or a neutral-walk artifact of renormalization.

## Experimental methodology

For each major mechanism, the intended workflow is:

1. State a testable hypothesis.
2. Define a control run.
3. Change one independent variable.
4. Measure dependent outcomes across multiple seeds.
5. Record population, cell counts, energy flows, births/deaths, trait distributions, stability, and runtime.
6. Distinguish observations from interpretation.

Do not claim multicellularity or cooperation has emerged from a single run.
