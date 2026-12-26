# MulticellSim

## Documentation

- [Wiki Home](wiki/Home.md)
- [Getting Started](wiki/Getting-Started.md)
- [Simulation Guide](wiki/Simulation-Guide.md)
- [Architecture](wiki/Architecture.md)
- [Roadmap](wiki/Roadmap.md)
- [Contributing](wiki/Contributing.md)

MulticellSim is a C++20 / SFML evolutionary simulation workspace. The long-term goal is to study whether multicellular organization can emerge from unicellular organisms through inheritance, variation, mutation, environmental pressure, and selection — not by hard-coding multicellular body plans.

The current build is an experimental foundation plus a working unicellular survival loop: organisms sense food, move, eat, metabolize, starve or age out, and reproduce asexually when they have enough energy. Heritable cell traits mutate each generation, the renderer draws each cell's vision cone, and producer cells can now harvest a radial light gradient for energy. It is intentionally incomplete: adhesion, differentiation, and energy storage are still being built in phases.

## Project wiki

The [project Wiki](https://github.com/Souhail-El-Hamdany/multicellsim/wiki) contains detailed guides and reference pages. Its Markdown source is maintained in [`wiki/` on the `docs/repository-wiki` branch](https://github.com/Souhail-El-Hamdany/multicellsim/tree/docs/repository-wiki/wiki). For the manual publishing workflow, see the [wiki contributing guide](https://github.com/Souhail-El-Hamdany/multicellsim/blob/docs/repository-wiki/wiki/Contributing.md#publishing-the-wiki).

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
- Vision-cone rendering: each cell draws a translucent FOV/range cone along its heading. A cell's heading is its radial outward facing (organism center → cell), and cones wrap across toroidal edges to match sensing.
- Food particles use deferred erasure: dead food remains allocated for one extra tick so organisms holding raw `Food*` targets can observe `isAlive() == false` before the object is freed (fixes an intermittent use-after-free crash/hang).
- Basic stats/snapshots and CSV output for organism/cell/food counts, births/deaths, energy averages, and per-ability trait means/stddevs across the cell population.
- SFML renderer for organisms, cells, food, and per-cell vision cones.
- Built-in self-tests for spatial queries, lifecycle, determinism, CSV logging, fixed-step timing, food determinism/consumption, metabolism/mortality, reproduction, and genome traits/mutation.

Current biological scope is deliberately narrow:

- Organisms are unicellular: one `Organism` with one `Cell`.
- Cells carry heritable traits: radius, consumer/producer/storage/sensor/motor percentages, sense range, FOV, and metabolism rate. Percentages gate abilities (`consumerPct` → eating, `sensorPct` → food sensing, `motorPct` → propulsion, `producerPct` → light harvesting). Storage ability is not mechanically implemented yet.
- FOV and sense range are derived during mutation and founder randomization; the range cap scales with `sqrt(sensorPct)` so low-sensor cells keep usable range.
- Founders spawn with viable-biased randomized genomes (consumer/sensor/motor heavy, producer/storage light), orientations, starting energies, and cell polar offsets; ability percentages renormalize to sum to 100.
- A selectable light distribution is owned by `World`: `uniform`, `radial` (bright center, default), or `edge` (bright rim), scaled by `World::setLightLevel`. `producerPct` cells convert light into energy continuously each tick via `Cell::produceEnergy`, capped at `CELL_MAX_ENERGY`.
- Energy flux accounting: produced/consumed/metabolized totals accumulate per log interval and are exported as `energy_produced,energy_consumed,energy_metabolized` CSV columns.
- CLI: `--light-mode uniform|radial|edge` and `--light-level F` for headless and interactive runs.
- Metabolism drains cell energy every tick at the cell's trait rate; production is applied before the burn so producers can fund their own metabolism. Organisms die from starvation at zero energy or from `MAX_AGE_SECONDS`.
- Reproduction is seed-deterministic asexual reproduction with mutation: the child inherits a mutated copy of the parent's `Genome`, pays nothing itself, and the parent pays `REPRODUCTION_COST`.
- Motor propulsion is centripetal: motor cells push toward the organism center and the organism recoils along the vector sum of motor-cell offsets. The body rotates at a limited turn rate so net thrust points at the target; symmetric motor layouts cancel out, and speed scales with net thrust. Wander headings persist for a randomized interval instead of re-rolling every tick. There is no adhesion, differentiation, or light/producer mechanics yet.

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
- `--light-mode uniform|radial|edge` — light distribution (default `radial`).
- `--light-level F` — ambient light intensity override.
- `--mutation-rate F` — per-gene mutation probability override (clamped to [0,1]).

CSV columns currently logged:

```text
time, organisms, unicellular, multicellular, cells, food, births, deaths,
avg_organism_energy, avg_cell_energy, avg_cells_per_organism, max_cells_per_organism,
avg_consumer_pct, stddev_consumer_pct, avg_motor_pct, stddev_motor_pct,
avg_producer_pct, stddev_producer_pct, avg_sensor_pct, stddev_sensor_pct,
avg_storage_pct, stddev_storage_pct,
avg_radius, stddev_radius, avg_sense_range, stddev_sense_range,
avg_metabolism_rate, stddev_metabolism_rate, avg_genome_cells,
energy_produced, energy_consumed, energy_metabolized,
genome_diversity, mutation_rate
```

## Roadmap

The implementation is organized into research phases. Each phase should establish a measurable baseline before adding more complexity.

- Phase 1 — Unicellular baseline: food, movement, metabolism, mortality, asexual reproduction, heritable traits, mutation, trait statistics, and a 10-seed baseline experiment are done; parameter tuning continues.
- Phase 2 — Environmental energy sources: complete. Light distribution modes (2.1/2.2) and energy accounting (2.3) are done; see experiment results below.
- Phase 3 — Genetic architecture: gene-table genome with per-slot cell blueprints, `develop()` phenotype seam, configurable mutation rate, genome diversity stats, and a mutation-rate sweep are done; see experiment results below.
- Phase 4 — Cell division and adhesion: cellular aggregates, attachment rules, stability.
- Phase 5 — Energy storage and cooperation: storage cells and energy transfer.
- Phase 6 — Sensor cells: directional FOV/range sensing integrated with spatial queries.
- Phase 7 — Motor cells and organism movement: centripetal motor-force model, translation/rotation, internal vs external forces.
- Phase 8 — Specialization and differentiation: developmental rules and costs/benefits of specialization.
- Phase 9 — Emergent multicellularity experiments: controlled comparisons across adhesion, resources, mutation, reproduction, and specialization.
- Phase 10 — Advanced extensions: signaling, neural/distributed coordination, and richer environmental interactions after the baseline is stable.

## Baseline experiment results

Setup for all runs: 10 independent seeds (1–10), 36,000 fixed ticks each (≈600 sim-seconds), headless. Raw CSVs are kept out of the repo (`exp/` is git-ignored).

### Phase 1.7 baseline (pre-light, pre-trait-randomization)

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

### Regression found during Phase 2.1 integration

Fully randomizing founder genomes (uniform 0–100% per ability, normalized to sum 100) collapsed viability: an intermediate 10-seed run produced **10/10 extinctions by t≈120s** with only ~10–25 births. Diagnosis from CSVs: mean `sensorPct` ≈ 17–20 capped `senseRange` at ~20px via the linear `121·sensorPct/100` rule, and `motorPct` ≈ 20 scaled movement speed to ~16px/s — organisms could barely detect or reach food. This was a genome-architecture problem, not a config problem.

### Stabilization experiment (post-fixes)

Changes applied: `TARGET_FOOD_COUNT` 200, `REPRODUCTION_COST` 40, `OFFSPRING_ENERGY` 30, `REPRODUCTION_ENERGY_THRESHOLD` 50, sqrt-softened `senseRange` cap (`121·√(sensorPct/100)`), viable-biased founder `randomize()` ranges, plus radial light gradient and producer energy generation.

| seed | final org | extinct | births | deaths | avg energy | consumer % | motor % | producer % |
|-----:|----------:|--------:|-------:|-------:|-----------:|-----------:|--------:|-----------:|
| 1  | 100 | — | 1124 | 1034 | 56.1 | 25.3 | 31.8 | 9.1 |
| 2  | 100 | — | 1194 | 1104 | 62.0 | 23.7 | 27.7 | 11.5 |
| 3  | 100 | — | 1201 | 1111 | 63.2 | 25.7 | 27.7 | 6.7 |
| 4  | 100 | — | 1200 | 1110 | 61.2 | 23.7 | 33.0 | 8.9 |
| 5  | 100 | — | 1194 | 1104 | 55.6 | 19.5 | 35.5 | 13.2 |
| 6  | 100 | — | 942  | 852  | 63.3 | 19.1 | 38.1 | 9.3 |
| 7  | 100 | — | 1198 | 1108 | 60.7 | 24.0 | 30.1 | 9.0 |
| 8  | 100 | — | 1126 | 1036 | 59.7 | 22.2 | 34.8 | 8.6 |
| 9  | 100 | — | 1179 | 1089 | 46.2 | 21.1 | 34.6 | 8.0 |
| 10 | 100 | — | 1203 | 1113 | 46.0 | 26.8 | 31.4 | 7.9 |

Observations (not conclusions):

- **10/10 seeds persist at the cap** through t=600s — the bimodal extinction mode is gone on this protocol. Caveat: this run includes producer mechanics, so it is not a fully controlled comparison to Phase 1.7.
- `motorPct` drifts upward (~28–38 vs ~20 founder mean): faster organisms find food more reliably, consistent with selection on the motor-scaled speed model.
- `producerPct` stays small but nonzero (~7–13): producers gain a foothold near the light center without dominating — a reasonable starting point for Phase 2.2 distribution comparisons.
- `consumerPct` continues drifting down (~19–27), consistent with the partial-intake effect noted in Phase 1.7; whether that is adaptive or a renormalization artifact remains an open question.

Pipeline so far: Phase 1 unicellular baseline → trait statistics → founder genome randomization (regression) → movement/FOV fixes → Phase 2.1 light + producer mechanics → stabilization tuning → Phase 2.2/2.3 light-mode comparison and energy accounting → Phase 3 gene-table genome + mutation-rate sweep. Open tuning questions: whether producer income should carry more weight near the light center, and whether the consumer/sensor drift is adaptive or neutral.

### Phase 2.2/2.3 experiment — light distribution comparison + energy accounting

Setup: 3 light modes (`uniform`, `radial` bright-center, `edge` bright-rim) × 10 seeds × 36,000 ticks, all other config identical. New CSV columns `energy_produced,energy_consumed,energy_metabolized` are per-1-second-interval totals, averaged over each run below.

| mode | mean org | avg energy | consumer % | motor % | producer % | energy produced/s | energy consumed/s |
|------|---------:|-----------:|-----------:|--------:|-----------:|------------------:|------------------:|
| uniform | 92.0 | 51.9 | 25.0 | 31.9 | 8.3 | 3.51 | 164.0 |
| radial  | 91.9 | 51.5 | 25.2 | 31.3 | 8.8 | 2.57 | 160.3 |
| edge    | 93.1 | 52.9 | 24.9 | 31.9 | 8.4 | 1.19 | 168.1 |

Observations (not conclusions):

- **All modes are stable** — no extinction in any of the 30 runs; light distribution does not threaten viability at current parameters.
- **Trait drift is nearly identical across modes** (producer ~8–9%, consumer ~25%, motor ~32%): producer specialization is not yet responding to light geography.
- **Energy consumed (~160/s) dwarfs energy produced (~1–4/s)** — food accounts for roughly 98% of gross energy income. Light is currently a negligible subsidy, which explains why producer traits aren't under strong selection.
- Produced flux tracks the spatial distribution as expected (uniform > radial > edge mean light), but the absolute magnitude is too small to matter demographically.
- Implication for later phases: if producer cells are ever to matter, `PRODUCER_ENERGY_PER_LIGHT_UNIT` likely needs to be substantially higher, or food income reduced — otherwise light is decorative. That is a Phase 3+/experiment-design decision, not a bug.

### Phase 3.4 experiment — mutation-rate sweep

Setup: 6 mutation rates (0.0, 0.05, 0.1, 0.25, 0.5, 1.0 per-gene probability) × 10 seeds × 36,000 ticks (600 sim-seconds), all other config identical. `--mutation-rate` is now a runtime CLI override; the rate in effect is logged per row in the `mutation_rate` column. A shorter 300s pass (18,000 ticks) was run first with identical qualitative results. Raw CSVs: `exp/mutation_sweep_600s/`; analyzer: `experiments/mutation_sweep/analyze.py`.

| rate | extinct | mean trait stddev | mean genome diversity | mean births | mean final org |
|-----:|--------:|------------------:|----------------------:|------------:|---------------:|
| 0.00 | 0/10    | 3.23              | 0.262                 | 1155.6      | 100.0          |
| 0.05 | 0/10    | 4.19              | 0.331                 | 1148.2      | 99.8           |
| 0.10 | 0/10    | 4.80              | 0.323                 | 1170.2      | 100.0          |
| 0.25 | 0/10    | 5.78              | 0.393                 | 1182.7      | 100.0          |
| 0.50 | 0/10    | 6.95              | 0.431                 | 1171.4      | 100.0          |
| 1.00 | 1/10    | 7.22              | 0.453                 | 1063.1      | 89.9           |

Observations (not conclusions):

- **Standing genetic variance scales monotonically with mutation rate** — trait stddev roughly doubles from rate 0 to 1.0, and genome diversity rises ~73%. Rate 0 still shows diversity ~0.26 because the 10 randomized founders seed the population; without mutation that founder variance persists.
- **Survival is robust across rates in this environment** — every run at rate ≤0.5 saturates `MAX_POPULATION` (100) by t=600s. Food is abundant enough that selection cannot discriminate mutation regimes at this timescale.
- **The only extinction is at rate 1.0** (seed 6, t≈85s, only 23 births) — an early-collapse event while the population was still small, plausibly founder bad luck rather than mutation load, but it is the only regime showing any cost. Births at rate 1.0 are ~9% below the other conditions, consistent with a small mutation-load effect on reproduction.
- **The "intermediate rate maximizes persistence" hypothesis is neither supported nor refuted** — the current environment is too benign to make mutation rate a survival variable. Discriminating it requires harsher conditions (scarce food, weaker light, predation) where heritable variance actually trades off against error load. That is a Phase 9 experiment-design question.
- Default `MUTATION_RATE = 0.25` remains reasonable: mid-range variance injection with no observed demographic cost.

## Experimental methodology

For each major mechanism, the intended workflow is:

1. State a testable hypothesis.
2. Define a control run.
3. Change one independent variable.
4. Measure dependent outcomes across multiple seeds.
5. Record population, cell counts, energy flows, births/deaths, trait distributions, stability, and runtime.
6. Distinguish observations from interpretation.

Do not claim multicellularity or cooperation has emerged from a single run.
