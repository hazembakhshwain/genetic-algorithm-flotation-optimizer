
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

## 🧠 Fitness Evaluation Strategy

Each circuit is scored based on:
- **Revenue** from correctly sorted valuable materials (e.g., Palusznium in Palusznium outlet)
- **Penalties** for:
  - Waste in either output stream
  - Valuable material in the wrong stream

Final `Fitness = Revenue - Penalty`, with:
- Penalties added for incorrectly sorted output or failed convergence
- Tailings stream incurs no reward or penalty

---

## 📟 Core Interfaces

**Circuit Validity Check:**

```cpp
bool Check_Validity(int vector_size, int* circuit_vector);
```

**Circuit Evaluation (Fitness):**

```cpp
double Evaluate_Circuit(int vector_size, int* circuit_vector,
                        int parameter_size, double* volume_parameters,
                        double tolerance, int max_iterations);
```

---

## 👥 Team Structure & Responsibilities

| Team                     | Members | Responsibilities                                                                                                                                                                                                                                                              |
| ------------------------ | ------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **A: Genetic Algorithm** | 2       | - Core GA loop: selection, crossover, mutation<br> - Elitism and fitness-based selection<br> - Hyperparameter support via `Config.h`<br> - Continuous GA (optional): `βᵢ` per unit<br> - Parallel evaluation via OpenMP (optional)<br> - Convergence tracking and tuning logs |
| **B: Simulator**         | 2       | - Mass balance simulation<br> - Kinetics via residence time<br> - Iterative solver with convergence checks<br> - Fitness evaluation with revenue/penalty logic                                                                                                                |
| **C: Validity Checker**  | 2       | - Detect structural issues (unreachable units, loops, single-output circuits)<br> - Recursive traversal and tagging<br> - Invalid circuit diagnostics and tests                                                                                                               |
| **D: Visualization**     | 2       | - Graph rendering of circuit layout (`plot.py`)<br> - Optional: bridge via `cplot.cpp`<br> - Visual diagnostics for valid/invalid circuits<br> - Animated or comparative graphs for presentation                                                                              |

---

## 📦 Team Deliverables Summary

| Deliverable                            | Owner(s)   |
| -------------------------------------- | ---------- |
| `Genetic_Algorithm.cpp/h`              | Team A     |
| `run_experiments.cpp`                  | Team A & B |
| `Config.h/cpp`                         | All Teams  |
| `Evaluate_Circuit(...)`                | Team B     |
| `Check_Validity(...)`                  | Team C     |
| `plot.py`, `cplot.cpp`                 | Team D     |
| `test_*.cpp` unit tests                | Each Team  |
| `PRESENTATION.md`                      | All Teams  |
| `EXPERIMENT_LOG.md`, `DESIGN_NOTES.md` | Team A & B |

---

## 🛠️ GitHub Management & Workflow

### 🔄 Branching Model

* `main` — Stable, reviewed code
* `dev` — Integration branch
* `feature/<module>-<task>` — Active development branches

### 📂 Sample Feature Branches

| Branch Name             | Team | Purpose                           |
| ----------------------- | ---- | --------------------------------- |
| `feature/ga-core`       | A    | Core GA loop, mutation, crossover |
| `feature/sim-engine`    | B    | Kinetics, mass balance solver     |
| `feature/validity-core` | C    | Traversal, loop checks            |
| `feature/vis-output`    | D    | Graphviz visuals                  |

### 🧾 Issues & Labels

Use GitHub Issues with tags:

* `module: GA`, `module: SIM`, `module: VAL`, `module: VIS`
* `type: enhancement`, `type: bug`, `type: test`, `type: docs`
* `status: to-do`, `in-progress`, `in-review`, `done`

### ✅ Pull Requests

* All PRs target `dev`, require review, and must:

  * Summarize changes
  * Reference issues
  * Include test results

### 📊 GitHub Projects Board

Columns:

* 📥 To Do
* 🛠 In Progress
* 🧪 In Review
* ✅ Done

---

## 💡 Additional Tips

* Use `EXPERIMENT_LOG.md` to record tuning tests
* Document assumptions in `DESIGN_NOTES.md`
* Agree on vector formats before module integration
* Visuals are critical for debugging and presentation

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

Editable in `Config.h`:

* `POPULATION_SIZE`
* `MUTATION_RATE`
* `CROSSOVER_PROBABILITY`
* `MAX_GENERATIONS`
* `FITNESS_THRESHOLD`
* `USE_CONTINUOUS_GA` (for `βᵢ` scaling)

All hyperparameters can also be passed or modified in `run_experiments.cpp`.

---

## 🧪 Testing Strategy

* Unit tests for all core modules in `tests/`
* Validate on hand-built vectors
* Include:

  * Validity logic tests
  * Convergence & divergence tests
  * Fitness edge cases (e.g., misrouted valuable material)
* Use `ctest` or build automation

---

## 🏆 Optional Enhancements (Bonus Marks)

Aim for additional marks by implementing:

* **Continuous GA support** (`βᵢ` vector for volumes)
* **Dual-vector optimization** (discrete + continuous)
* **OpenMP parallelization** of evaluation loop
* **Parameter sensitivity analysis** (e.g., changing prices)
* **Design recommendations** based on patterns found
* **Animated or layered visualizations** of circuit evolution

---

## 🎥 Final Presentation (20 Marks)

Your group must record a 15-minute video aimed at a non-technical client. It should clearly cover:

* Project goal and methodology
* Overview of genetic algorithm implementation
* Base case results (10 units, default economics)
* Convergence and tuning analysis
* How design changes with economics
* Visual demonstrations of results and insights
* Strengths and limitations of your approach

---



