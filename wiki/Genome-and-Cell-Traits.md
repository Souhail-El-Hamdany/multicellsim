# Genome and Cell Traits

## Structure (Phase 3)

`Genome` is an organism-level blueprint holding `std::vector<CellTraits> cellTraits` — one slot per cell the organism will develop. Today every genome has exactly one slot; Phase 4 cell division will grow the vector. `Organism` builds its cells from `Genome::develop()`, which returns phenotype-ready trait copies (derived fields computed); cells never alias blueprint memory.

Heritable traits are described by the `GENE_TABLE` (`GeneSpec` entries keyed by `TraitId`): each gene declares its `CellTraits` field, clamp bounds, additive mutation step, founder randomization range, and group. Mutation and randomization iterate the table, so adding a heritable trait means adding one row.

- `Genome::randomize(rng)` — viable-biased founder initialization, one slot.
- `Genome::mutate(rng, mutationRate)` — per-gene Bernoulli gate (`MulticellConfig::MUTATION_RATE`), additive ±delta clamped to bounds.
- `Genome::develop()` — blueprint → phenotype traits; normalizes ability percentages, applies the sqrt-softened sense-range cap, and derives FOV.
- `Genome::normalizedTraitVector(slot)` — blueprint traits scaled to [0,1] via gene bounds; used for the `genomeDiversity` population statistic.

## Ability traits

Ability percentages are normalized after mutation/development so they sum to 100.

| Trait | Current mechanical effect |
|---|---|
| `consumerPct` | Scales whether/at what fraction a cell consumes reached food |
| `producerPct` | Scales local light-to-energy production |
| `storagePct` | Stored in the genome; mechanics are not implemented |
| `sensorPct` | Scales sense range; derived field-of-view narrowing |
| `motorPct` | Contributes to movement force |

## Physical traits

- `radius`: cell size, clamped between 0.5 and 5.0
- `senseRange`: capped by sensor percentage with a sqrt-softened formula
- `FOV`: derived from sensor percentage and sense range (not a gene)
- `metabolismRate`: energy consumed per second
- `color`: inherited visual property; not part of the gene table

## Founders and offspring

Founders use viable-biased random ranges rather than uniform random abilities. Offspring receive a cloned genome mutated at `MulticellConfig::MUTATION_RATE` per gene per reproduction; the rate is recorded in the CSV `mutation_rate` column.

Offspring reproduce with their own genome but inherit no stored biological state beyond the mutated trait copy.

## Statistics

`MulticellStats` reports per-trait mean/stddev across cells, `avgGenomeCells` (blueprint slots per organism), and `genomeDiversity` (mean pairwise distance between normalized blueprint trait vectors). Both are logged to CSV.

## Open interpretation

Trait distributions in baseline runs may reflect selection, drift, renormalization effects, or parameterization. Do not interpret an observed mean shift as adaptation without a controlled comparison and an explicit hypothesis.
