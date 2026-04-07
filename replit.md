# Computer Science Project Template

## Overview
A C++ parallel computing project template with OpenMP-based parallel processing examples and an MPI distributed computing skeleton.

## Project Structure

```
├── Parallel_PartA/   - Basic OpenMP hello world (parallel for loop)
├── Parallel_PartB/   - Particle position alteration simulation (OpenMP)
├── Parallel_PartC/   - Particle distance & center point calculations (OpenMP reductions)
├── Distributed_PartA/ - MPI distributed computing skeleton (stub)
└── run_all.sh        - Script to build and run all parts
```

## Build System
- **Language:** C++17
- **Build:** GNU Make (each subdirectory has its own `makefile`)
- **Parallelism:** OpenMP (`-fopenmp` flag)
- **Distributed:** MPI (`<mpi.h>`) — skeleton only, MPI not installed

## Running the Project
The workflow runs `bash run_all.sh` which:
1. Rebuilds all three parallel parts using `make -B`
2. Runs each executable in sequence showing output

## Workflow
- **Name:** Start application
- **Type:** console (no web server/frontend)
- **Command:** `bash run_all.sh`

## Notes
- MPI (`mpirun`) is not available in this environment; `Distributed_PartA` is a skeleton only
- The three Parallel parts compile and run successfully with OpenMP
