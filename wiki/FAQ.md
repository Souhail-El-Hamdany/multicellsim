# FAQ

## Are organisms multicellular today?

No. Organisms are currently unicellular. A single cell is the current starting condition.

## Is multicellularity already emerging?

No. Adhesion and stable cell aggregation are not implemented. The project has not yet established emergent multicellularity.

## What does seeded determinism guarantee?

The same seed and code/configuration should produce the same world RNG sequence. It is useful for controlled comparisons, not evidence that a biological result is externally reproducible.

## What is the fixed timestep?

Simulation updates use 1/60 second steps. Wall-clock render speed is separate and may be adjusted with the time-scale control or headless execution.

## What is the world boundary behavior?

The world wraps at all edges. Targets and movement positions are converted with toroidal distance and delta helpers.

## Which traits are mechanically active?

Consumer, producer, sensor, motor, radius, sense range, field of view, and metabolism are active to varying degrees. Storage is represented in the genome but not mechanically implemented.

## Why distinguish observations from interpretations?

A population or trait change can be affected by drift, parameterization, mutation, resources, and renormalization. A clear control and multiple seeds are needed before assigning an adaptive explanation.
