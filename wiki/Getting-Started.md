# Getting Started

## Requirements

- Windows
- Visual Studio with C++20 support
- SFML headers and libraries configured by the repository
- Matching SFML runtime DLLs in `x64\Debug`

## Build

```powershell
& "C:\Program Files\Microsoft Visual Studio\18\Community\MSBuild\Current\Bin\MSBuild.exe" `
  MulticellSim.slnx -p:Configuration=Debug -p:Platform=x64 -m
```

The executable is written to `x64\Debug\MulticellSim.exe`.

## Interactive run

```powershell
.\x64\Debug\MulticellSim.exe
```

| Key | Action |
|---|---|
| Space | Pause/resume |
| Up | Increase time scale |
| Down | Decrease time scale |
| R | Restart with the same seed |
| N | Restart with a new random seed |
| Esc | Close |

## Self-tests

```powershell
.\x64\Debug\MulticellSim.exe --selftest
```

Checks cover spatial queries, lifecycle queues, deterministic RNG, CSV logging, fixed-step behavior, food, metabolism, reproduction, and genome traits/mutation.

## Headless experiment

```powershell
.\x64\Debug\MulticellSim.exe --headless --bench --ticks 36000 --seed 7 --csv run_seed7.csv
```

| Option | Purpose |
|---|---|
| `--headless` | Run fixed steps without opening SFML |
| `--selftest` | Run self-tests and exit |
| `--bench` | Report wall-clock timing |
| `--ticks N` | Set the number of fixed simulation steps |
| `--seed S` | Set an integer seed, or use `random` |
| `--csv PATH` | Choose the CSV output path |

The fixed timestep is 1/60 second, so 36,000 ticks are approximately 600 simulated seconds.
