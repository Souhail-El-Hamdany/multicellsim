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

## Publishing the wiki

The Markdown files in `wiki/` on the `docs/repository-wiki` branch are the source of truth; the GitHub Wiki is a published copy. After editing the source files, publish them with:

```sh
git clone --branch docs/repository-wiki https://github.com/Souhail-El-Hamdany/multicellsim.git multicellsim-source
git clone https://github.com/Souhail-El-Hamdany/multicellsim.wiki.git multicellsim-wiki
cp multicellsim-source/wiki/*.md multicellsim-wiki/
cd multicellsim-wiki
git add -A
git commit -m "Sync wiki from docs/repository-wiki"
git push
```

If a source page is removed, remove the corresponding page from `multicellsim-wiki/` before staging so the published Wiki does not retain a stale page.
