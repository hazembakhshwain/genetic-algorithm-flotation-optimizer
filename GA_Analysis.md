# Genetic Algorithm Implementation

This document explains the main functions and logic in the [`GeneticAlgorithm`] class, including parameter usage, mutation/crossover, and the main optimisation loop.

---

## 1. **Key Functions and Their Roles**

### **Constructors**
- **Mixed (int + real):**
  Initialises for problems with both integer and real-valued genes.

- **Int-only:**
  For integer-only optimization.

- **Real-only:**
  For real-valued optimization.

---

### **Population Initialization**
- **`initializePopulation()`**
  - Randomly generates the initial population within the provided bounds for each circuit.

---
### **Fitness and Validity**
- **`evaluateFitness(int_vec, real_vec)`**
  - Calls the fitness function for the current individual.

- **`validateSolution(int_vec, real_vec)`**
  - Calls the validity function to check if the individual is feasible.

---

### **Selection**
- **`selectParents(population, fitness_scores)`**
  - Uses roulette-wheel (fitness-proportional) selection to choose parents for the next generation.

---

### **Crossover**
- **`crossover(parent1, parent2)`**
  - Two-point crossover for integer.
  - Uniform crossover for real.

- **`crossoverPair(parent1, parent2)`**
  - Produces two children from two parents using the above strategies.

---

### **Mutation**
- **`mutate(individual)`**
  - Each circuit has a probability (`mutation_rate`) of being mutated:
    - Integer vectors: replaced with a new random value within bounds.
    - Real vectors: perturbed by Gaussian noise, clamped to bounds.

---

### **Diversity Calculation**
- **`calculateDiversity()`**
  - Computes average pairwise diversity (Hamming for ints, Euclidean for reals).

---

### **Main Optimization Loop**
- **`optimize()`**
  - Runs the genetic algorithm for `max_iterations` generations:
    1. Initialise population size n of random valid vectors  
    1. Evaluate fitness and validity for all individuals.
    2. Keep the best individual (elitism).
    3. Select parents using fitness-proportional selection
    4. Generate offspring via crossover and mutation.
    5. Replace the population.
    7. At the end, updates the best solution found.

---

## 3. **Parameter Summary**

- **`population_size`**: Number of individuals per generation.
- **`max_iterations`**: Number of generations to run.
- **`mutation_rate`**: Probability of mutating each gene.
- **`crossover_rate`**: Probability of crossover between parents.
- **`int_bounds` / `real_bounds`**: Per-gene min/max for initialisation and mutation.

---

## 4. **Switching Between Mutation and Crossover**

- **Crossover** is applied with probability `crossover_rate` for each pair of parents.
- **Mutation** is applied independently to each gene of each child with probability `mutation_rate`.


- next steps: 
parallelise, test correctness with real fitness functions and validity functions, unit tests?, hyperparameter tuning, experiment with different mutation types? Plots? 
