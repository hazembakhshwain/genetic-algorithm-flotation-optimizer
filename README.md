
# 🧬 The Palusznium Rush — Genetic Algorithm Optimization Project

Welcome to our final project for **Applying Computational Science**. This project aims to develop a **Genetic Algorithm (GA)** that optimizes mineral separation circuits for maximum economic return, balancing recovery and purity across two valuable materials: **Palusznium** and **Gormanium**.

---

## 🚀 Objective

Use a modular, C++-based simulation framework to:
- Model mass flow through mineral processing circuits
- Evaluate recovery and purity for two concentrate products
- Apply a Genetic Algorithm to search for high-value circuit configurations
- Visualize the structure and performance of resulting circuits

---

## ✅ Deliverables

By the end of the project, we aim to have:

- ✅ A working **Genetic Algorithm** engine for discrete and (optionally) continuous cases
- ✅ A full **circuit simulation** based on mass balance and kinetic recovery models
- ✅ A robust **validity checker** to pre-filter infeasible circuit configurations
- ✅ A **visualization suite** using Python/Graphviz for result diagrams
- ✅ A **command-line runner** to automate experiments and convergence studies
- ✅ A **15-minute presentation video** summarizing methodology, results, and insights
- ✅ Optional: Parallelized GA execution (OpenMP or script batching)

---

## 🧬 Circuit Vector Format

For `n` units, the circuit is encoded as a vector of length `2n + 1`:

- Entry `2i` = concentrate destination of unit `i`
- Entry `2i + 1` = tailings destination of unit `i`
- Entry `2n` = destination unit of the **feed**

**Destination values:**
- `0` to `n-1` → internal units
- `n` → Palusznium outlet
- `n+1` → Gormanium outlet
- `n+2` → Tailings outlet

**Note:** Feed must enter a unit (`0 ≤ feed_dest < n`), not a final stream.

---

## 👥 Team Structure & Responsibilities

Our team is divided into four subteams, each focused on a specific module. These modules are independently developed but designed to integrate seamlessly through agreed data structures (e.g., circuit vector, unit flow data).

| Team                     | Members | Responsibilities                                                                                       |
|--------------------------|---------|--------------------------------------------------------------------------------------------------------|
| **A: Genetic Algorithm** | 2       | - Implement core GA loop (selection, crossover, mutation)<br> - Integrate fitness calls from the simulator<br> - Support configuration of hyperparameters (`Config.h`)<br> - Implement continuous GA support (optional): extend with `βᵢ` floats for volume scaling<br> - Parallelize circuit evaluation using OpenMP (optional)<br> - Test GA using mock fitness before integration<br> - Provide convergence plots and performance stats for `EXPERIMENT_LOG.md` |
| **B: Simulator**         | 2       | - Build mass balance simulator for steady-state flow<br> - Use successive substitution with convergence threshold<br> - Implement kinetic model using residence time and rate constants<br> - Calculate monetary fitness value (including penalties)<br> - Handle divergence gracefully and penalize non-converging circuits<br> - Interface: `Evaluate_Circuit(...)` function for use by GA |
| **C: Validity Checker**  | 2       | - Implement fast validity checks before simulation:<br>   ▸ No self-recycle<br>   ▸ All units reachable from feed<br>   ▸ At least 2 outputs reachable<br> - Use recursive graph traversal with cycle detection<br> - Provide `Check_Validity(...)` function<br> - Provide diagnostics for invalid structures<br> - Create tests for intentionally broken circuits |
| **D: Visualization**     | 2       | - Convert circuit vector into directed graphs using Graphviz (`plot.py`)<br> - Optionally use `cplot.cpp` bridge for C++ pipeline<br> - Annotate with stream connections and performance metrics<br> - Export high-resolution images for results and presentation<br> - Include visual samples of optimal and invalid circuits<br> - Assist with final `PRESENTATION.md` slides and visuals |

---

## 📦 Team Deliverables Summary

| Deliverable                                | Owner(s)         |
|--------------------------------------------|------------------|
| `Genetic_Algorithm.cpp/h`                  | Team A           |
| `run_experiments.cpp`                      | Team A & B       |
| `Config.h/cpp`                             | All Teams        |
| `Evaluate_Circuit(...)`                    | Team B           |
| `Check_Validity(...)`                      | Team C           |
| `plot.py`, `cplot.cpp`                     | Team D           |
| `test_*.cpp` unit tests                    | Each Team        |
| `PRESENTATION.md`                          | All Teams        |
| `EXPERIMENT_LOG.md`, `DESIGN_NOTES.md`     | Team A & B       |

---

## 🛠️ GitHub Management & Workflow

We use GitHub to coordinate development, manage code quality, and track progress.

### 🔄 Branching Model

- `main` — Stable, production-ready code (merge only after review)
- `dev` — Staging/integration branch for tested work
- `feature/<module>-<short-name>` — Feature branches per team (e.g. `feature/ga-crossover`, `feature/validity-check`)

### 📂 Example Feature Branches

| Branch Name               | Team     | Purpose                        |
|---------------------------|----------|--------------------------------|
| `feature/ga-core`         | A        | GA core loop, mutation, crossover |
| `feature/sim-kernels`     | B        | Kinetic models, unit flows     |
| `feature/validity-core`   | C        | Graph traversal, cycle detection |
| `feature/vis-render`      | D        | Circuit graph rendering        |

### 🧾 Issues & Labels

Use GitHub Issues to log tasks, bugs, and improvements.

**Label your issues with:**
- `module: GA`, `module: SIM`, `module: VAL`, `module: VIS`
- `type: enhancement`, `type: bug`, `type: test`, `type: docs`
- `status: to-do`, `status: in-progress`, `status: in-review`, `status: complete`

### ✅ Pull Request Guidelines

- PRs go from `feature/*` → `dev`
- All PRs must include:
  - A clear title and summary of changes
  - Reference to the issue(s) they resolve
  - Checklist of implemented features/tests
- PRs must be reviewed by **at least one other team member** before merging

### 🗂️ GitHub Projects (Kanban Board)

We use a GitHub **Project Board** to track tasks. Columns:

- 📥 To Do
- 🛠️ In Progress
- 🔍 In Review
- ✅ Done

Cards are linked to issues and can be filtered by label or team.

---

## 💡 Additional Tips

- Use `docs/EXPERIMENT_LOG.md` to track performance benchmarks and tuning decisions.
- Use `docs/DESIGN_NOTES.md` to log assumptions, data formats, and vector structure decisions.
- Create visualizations frequently to debug structure and flow correctness.
- Document all core functions and interfaces clearly in `.h` files for easier collaboration.

---

## 🗂️ Directory Structure

```bash
acs-palusznium-rush-pentlandite/
├── CMakeLists.txt
├── README.md                      # ← You are here
├── Problem Statement.pdf
│
├── include/
│   ├── CCircuit.h                 # [Team B & C] Circuit-level structure and connectivity
│   ├── CSimulator.h               # [Team B] Mass balance & fitness evaluation
│   ├── CUnit.h                    # [Team B] Separation unit model and equations
│   ├── Validity_Checker.h         # [Team C] Circuit validation logic and graph traversal
│   ├── Genetic_Algorithm.h        # [Team A] Genetic algorithm interface
│   └── Config.h                   # 🆕 [All Teams] Shared constants and economic parameters
│
├── src/
│   ├── CCircuit.cpp               # [Team B & C] Implements circuit behavior and data flows
│   ├── CSimulator.cpp             # [Team B] Solver and fitness calculations
│   ├── CUnit.cpp                  # [Team B] Unit-level recovery and kinetics
│   ├── Validity_Checker.cpp       # [Team C] Implements recursive validity checks
│   ├── Genetic_Algorithm.cpp      # [Team A] GA logic: selection, crossover, mutation
│   ├── Config.cpp                 # 🆕 [All Teams] Optional: Read configs or define tunables
│   ├── main.cpp                   # [All Teams] Entry point for integration and testing
│   └── run_experiments.cpp        # 🆕 [Team A & B] Batch experiments, convergence analysis
│
├── plotting/
│   ├── plot.py                    # [Team D] Python-based Graphviz circuit visualizer
│   ├── cplot.cpp                  # [Team D] Optional: C++ bridge to Python visualizer
│   └── README.md
│
├── rng_examples/                 # [Reference Only] Thread-safe and unsafe RNG examples
│
├── tests/
│   ├── test_circuit_simulator.cpp    # [Team B] Unit tests for simulation and flow correctness
│   ├── test_genetic_algorithm.cpp    # [Team A] Tests for GA convergence and behavior
│   ├── test_validity_checker.cpp     # [Team C] Tests for valid/invalid circuit structures
│   └── test_utils.cpp                # 🆕 [All Teams] Shared test helpers or mock data
│
└── docs/
    ├── PRESENTATION.md           # 🆕 [All Teams] Final presentation outline and visual script
    ├── EXPERIMENT_LOG.md         # 🆕 [Team A & B] GA performance notes and parameter tracking
    └── DESIGN_NOTES.md           # 🆕 [All Teams] Design decisions, vector format, diagrams
````

---

## 🧠 Genetic Algorithm Configuration

These parameters are configured in `Config.h`:

* `POPULATION_SIZE`
* `MUTATION_RATE`
* `CROSSOVER_PROBABILITY`
* `MAX_GENERATIONS`
* `FITNESS_THRESHOLD`
* `USE_CONTINUOUS_GA` (optional toggle)

You can tune these in `run_experiments.cpp` or pass via a config file if extended.

---

## 🧪 Testing Strategy

* Write test cases under `tests/`
* Each module must include:

  * Interface-level tests
  * Integration tests with circuit vectors
  * Tests for convergence failures and degenerate circuits
* Use `ctest` via CMake to automate builds


---


