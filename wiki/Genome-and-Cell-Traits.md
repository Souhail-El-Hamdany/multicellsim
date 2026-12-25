# Genome and Cell Traits

## Ability traits

Ability percentages are normalized by `Genome::normalizeAbilityPercentages()` so they sum to 100.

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
- `FOV`: derived from sensor percentage and sense range
- `metabolismRate`: energy consumed per second
- `color`: inherited visual property

## Founders and offspring

Founders use viable-biased random ranges rather than uniform random abilities. Randomization and mutation are separate:

- `Genome::randomize()` initializes founder traits.
- `Genome::mutateCellTraits()` creates a mutated copy for asexual offspring.

Offspring reproduce with their own genome but inherit no stored biological state beyond the mutated trait copy.

## Open interpretation

Trait distributions in baseline runs may reflect selection, drift, renormalization effects, or parameterization. Do not interpret an observed mean shift as adaptation without a controlled comparison and an explicit hypothesis.
