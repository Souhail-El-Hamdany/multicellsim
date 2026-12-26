# Baseline Results

This page records established baseline observations from the README. It should remain separate from future conclusions and planned work.

## Phase 1.7 baseline

The 10-seed Phase 1.7 baseline reached bimodal outcomes:

- Some seeds persisted at the population cap.
- Other seeds declined and became extinct.
- Surviving populations drifted toward lower consumer percentage and higher sensor percentage.
- Surviving populations showed greater trait variability and higher mean energy.

These are observations, not proof of adaptation or causation.

## Regression after founder randomization

Fully random founder genomes caused broad extinction in an intermediate 10-seed run. Sensor and motor ranges were too low for the viability assumptions of the baseline.

The diagnosis led to:

- Viable-biased founder ranges
- Sqrt-softened sensor range
- Higher food target count
- Tuned reproduction constants

## Stabilization run

After the fixes and radial-light producer mechanics, all 10 stabilization seeds persisted at the population cap through 600 simulated seconds.

Observed directions included:

- Motor percentage drifted upward
- Producer percentage remained small but nonzero
- Consumer percentage continued drifting downward

The stabilization run is not a controlled comparison to pre-light behavior. It may reflect tuning, resource availability, producer mechanics, and genome-renormalization effects.

## Failure and maintenance findings

An intermittent dangling `Food*` target could cause crashes or hangs. The fix deferred dead-food erasure for one tick so target holders could observe `isAlive() == false` before erasure.

## Phase 2.2/2.3 — light distribution comparison

3 light modes (`uniform`, `radial`, `edge`) × 10 seeds × 600 simulated seconds, all other config identical.

| mode | mean org | avg energy | consumer % | motor % | producer % | energy produced/s | energy consumed/s |
|------|---------:|-----------:|-----------:|--------:|-----------:|------------------:|------------------:|
| uniform | 92.0 | 51.9 | 25.0 | 31.9 | 8.3 | 3.51 | 164.0 |
| radial  | 91.9 | 51.5 | 25.2 | 31.3 | 8.8 | 2.57 | 160.3 |
| edge    | 93.1 | 52.9 | 24.9 | 31.9 | 8.4 | 1.19 | 168.1 |

Observations:

- No extinction in any of the 30 runs; light distribution does not threaten viability at current parameters.
- Trait drift is nearly identical across modes — producer specialization is not yet responding to light geography.
- Energy consumed (~160/s) dwarfs energy produced (~1–4/s): food accounts for roughly 98% of gross income. Light is currently a negligible subsidy, which explains why producer traits are not under strong selection.
- Implication: if producer cells are to matter, `PRODUCER_ENERGY_PER_LIGHT_UNIT` likely needs to be much higher, or food income reduced.

## Phase 3.4 — mutation-rate sweep

6 per-gene mutation rates (0.0, 0.05, 0.1, 0.25, 0.5, 1.0) × 10 seeds × 600 simulated seconds, all other config identical. The rate is a runtime override (`--mutation-rate`) and is logged per CSV row.

| rate | extinct | mean trait stddev | mean genome diversity | mean births | mean final org |
|-----:|--------:|------------------:|----------------------:|------------:|---------------:|
| 0.00 | 0/10    | 3.23              | 0.262                 | 1155.6      | 100.0          |
| 0.05 | 0/10    | 4.19              | 0.331                 | 1148.2      | 99.8           |
| 0.10 | 0/10    | 4.80              | 0.323                 | 1170.2      | 100.0          |
| 0.25 | 0/10    | 5.78              | 0.393                 | 1182.7      | 100.0          |
| 0.50 | 0/10    | 6.95              | 0.431                 | 1171.4      | 100.0          |
| 1.00 | 1/10    | 7.22              | 0.453                 | 1063.1      | 89.9           |

Observations:

- Standing genetic variance scales monotonically with mutation rate; trait stddev roughly doubles from rate 0 to 1.0. Rate 0 retains ~0.26 diversity purely from founder variance.
- Every run at rate ≤0.5 saturates `MAX_POPULATION` (100) — survival is robust across rates in this environment.
- The only extinction is at rate 1.0 (seed 6, t≈85s, 23 births), an early collapse at small population size; births at rate 1.0 are ~9% below other conditions, consistent with a small mutation-load effect.
- The "intermediate rate maximizes persistence" hypothesis is neither supported nor refuted: the environment is too benign for mutation rate to act as a survival variable. Discrimination requires harsher conditions (scarce food, weaker light) — deferred to Phase 9 experiment design.
- Default `MUTATION_RATE = 0.25` remains reasonable.
