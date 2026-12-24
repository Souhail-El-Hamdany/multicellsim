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
