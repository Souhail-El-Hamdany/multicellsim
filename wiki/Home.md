# MulticellSim

MulticellSim is a C++20 / SFML evolutionary simulation workspace. It explores whether stable multicellular organization can emerge from unicellular organisms through inheritance, variation, mutation, environmental pressure, and selection.

Multicellularity is a research goal, not an implemented starting condition. The current build is an experimental unicellular survival baseline with producer-cell energy mechanics.

## Documentation

- [Getting Started](Getting-Started.md)
- [Simulation Guide](Simulation-Guide.md)
- [Architecture](Architecture.md)
- [Genome and Cell Traits](Genome-and-Cell-Traits.md)
- [Experimental Protocol](Experimental-Protocol.md)
- [Baseline Results](Baseline-Results.md)
- [Roadmap](Roadmap.md)
- [Contributing](Contributing.md)
- [FAQ](FAQ.md)

## Current status

**Implemented**
- Fixed-timestep simulation and seeded deterministic runs
- Toroidal world boundaries and spatial-grid queries
- Unicellular food sensing, movement, metabolism, and mortality
- Asexual reproduction, genome inheritance, and mutation
- Radial light and producer-cell energy generation
- SFML rendering and CSV statistics
- Built-in self-tests

**Partially implemented or planned**
- Cell division and adhesion
- Multicellular organisms
- Storage cells and energy transfer
- Differentiation and developmental rules
- Emergent-multicellularity experiments

See the [main README](https://github.com/Souhail-El-Hamdany/multicellsim) for a short project overview.
