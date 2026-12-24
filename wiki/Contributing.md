# Contributing

## Development workflow

1. Build and run the interactive executable.
2. Run `--selftest`.
3. Add or update focused self-tests for behavioral changes.
4. Preserve seeded determinism where randomness is involved.
5. Add experiment data or baseline summaries only with a documented setup and caveats.

## Where to change code

- `MulticellConfig.h`: tuning constants
- `World`, `Organism`, `Cell`: biological simulation behavior
- `SpatialGrid` / `Utils`: spatial and toroidal behavior
- `Genome`: inheritance and mutation
- `DataLogger` / `SimSnapshot` / `MulticellStats`: metrics and CSV schema
- `Renderer`: visualization
- `SelfTest.cpp`: correctness checks

## Experimental changes

Record:
- executable revision
- seed set
- tick count
- changed constants
- control configuration
- dependent metrics
- observations and interpretations

## Documentation expectations

Update this wiki when:
- a new mechanical capability changes the current/partial/planned status
- configuration names or CLI behavior change
- a reproducible baseline produces important results
- a failed approach reveals a useful design constraint
