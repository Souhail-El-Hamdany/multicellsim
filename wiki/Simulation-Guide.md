# Simulation Guide

## Current biological scope

Every organism is currently unicellular: each organism owns one cell. The organism layer already provides movement and lifecycle behavior, but stable cell division and adhesion are not implemented.

## Core entities

- **World**: owns organisms, food, spatial grids, seeded RNG, lifecycle queues, and the light field.
- **Organism**: owns cells and tracks position, orientation, age, target food, and reproduction cooldown.
- **Cell**: stores organism-local polar coordinates, a cached world position, energy, and inherited traits.
- **Food**: is a passive particle with finite energy.
- **Genome**: holds the inherited cell traits copied and mutated during asexual reproduction.

## Tick lifecycle

1. `Simulation` advances the fixed timestep.
2. `World` processes deferred organism/food additions and removals.
3. Organisms sense nearby food or wander.
4. Motor cells apply movement forces and the organism moves through the toroidal world.
5. Producer cells convert local light into energy.
6. Cells metabolize energy and die at zero energy.
7. Organisms can age out or reproduce when their conditions are met.
8. `Simulation` writes one CSV snapshot per configured log interval.

## Implemented mechanics

- Food sensing is performed through a spatial grid and constrained by sense range and field of view.
- Consumer cells transfer food energy when food is reached.
- Producer cells gain energy from the radial light gradient.
- Motor ability contributes to organism propulsion.
- Storage ability is represented in the genome but has no storage/transfer mechanics yet.
- Organisms use deferred queues so dead objects remain safe for one tick while targets release references.

## World boundaries

The world is toroidal in both dimensions. Movement and neighborhood queries wrap across the 800 x 800 world unless configuration changes.
