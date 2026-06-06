# Empirical Validation of Randomized Binary Search Trees (RBSTs)

## Overview
This repository contains the C++ implementation, experimental drivers, and analytical Python scripts used to empirically validate the theoretical guarantees of Randomized Binary Search Trees (RBSTs). It includes a full comparative study against standard Binary Search Trees (BSTs), encompassing insertion resilience ($O(n \log n)$ bounds) and long-term asymptotic degradation under asymmetric Hibbard deletions (replicating Eppinger's 1983 study).

## Directory Structure
* `src/`: Contains the core generic template implementations for the data structures (`RBST.h` and `BST.h`).
* `experiments/`: Contains the C++ driver programs for the three experimental phases.
* `scripts/`: Contains the Python visualization scripts.
* `results/`: Directory where the raw empirical CSV data is generated.
* `figures/`: Directory where the normalized and scaled vector PDF plots are generated.
* `report/`: Contains the complete LaTeX source files and the final compiled `report.pdf`.
* `Makefile`: Automates the compilation of the C++ experimental drivers.

## Prerequisites
To compile and execute the experiments, the following environments must be available:
* GCC Compiler (C++11 standard or higher)
* GNU Make
* Python 3.x
* Python Packages: `pandas`, `matplotlib`, `numpy`

## Compilation
A `Makefile` is provided in the root directory to automate the build process. To compile all three experimental drivers simultaneously, execute the following command in the terminal:

```bash
make
```

This will create a `build/` directory containing three executables: `experiment1`, `experiment2`, and `experiment3`.

## Execution of Experiments

### Phase 1: Insertion Resilience
Runs the $M=50$ permutations of sequential and random insertions across varying tree sizes ($n$).
```bash
./build/experiment1
```

### Phase 2: Short-Term Deletion Study (Eppinger Dip)
Simulates short-term structural compression using $N=2000$ and $M=200,000$ iterations.
```bash
./build/experiment2
```

### Phase 3: Long-Term Asymptotic Degradation
Forces the breakdown of the standard BST and tests RBST immunity using $N=200$ and $M=2,000,000$ iterations.
```bash
./build/experiment3
```

## Data Visualization
Once the experiments have finished executing and the raw data is populated in the `results/` folder, generate the publication-ready PDF plots by navigating to the `scripts/` directory and running the Python scripts:

```bash
cd scripts
python plot_phase1.py
python plot_phase2.py
python plot_phase3.py
```

The output graphics will automatically be saved to the `figures/` directory.

## Cleaning the Build
To remove all compiled binaries and clean the build environment:

```bash
make clean
```