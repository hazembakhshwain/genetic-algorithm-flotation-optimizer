#include <vector>
#include <random>
#include <algorithm>
#include <numeric>
#include <iostream>
#include <limits>
#include <cmath>
#include <set>
#include <tuple>
#include <functional>
#include <cassert>
#include "Genetic_Algorithm.h"
// #include <omp.h>

// Helper random number generators
namespace
{
  std::random_device rd;
  std::mt19937 rng(rd());

  int randint(int low, int high)
  {
    if (low >= high)
      return low;
    std::uniform_int_distribution<int> dist(low, high - 1);
    return dist(rng);
  }

  double randreal(double low, double high)
  {
    if (low >= high)
      return low;
    std::uniform_real_distribution<double> dist(low, high);
    return dist(rng);
  }
}

// Default validity checkers
bool all_true(int int_vector_size, int *int_vector, int real_vector_size, double *real_vector)
{
  return true;
}
bool all_true_ints(int int_vector_size, int *int_vector)
{
  return true;
}
bool all_true_reals(int real_vector_size, double *real_vector)
{
  return true;
}

// --- GeneticAlgorithm Implementation ---

// Mixed (int + real) constructor
GeneticAlgorithm::GeneticAlgorithm(
    int int_vector_size, int *int_vector,
    int real_vector_size, double *real_vector,
    MixedFitnessFunc fitness_func,
    MixedValidityFunc validity_func,
    const AlgorithmParameters &params) : _int_vector_size(int_vector_size),
                                         _int_vector(int_vector, int_vector + int_vector_size),
                                         _real_vector_size(real_vector_size),
                                         _real_vector(real_vector, real_vector + real_vector_size),
                                         _params(params),
                                         _mixed_fitness_func(fitness_func),
                                         _mixed_validity_func(validity_func ? validity_func : all_true),
                                         _problem_type(ProblemType::MIXED),
                                         _best_fitness(-std::numeric_limits<double>::infinity()),
                                         _best_int_solution(int_vector, int_vector + int_vector_size),
                                         _best_real_solution(real_vector, real_vector + real_vector_size)
{
  validateParameters();
}

// Int-only constructor
GeneticAlgorithm::GeneticAlgorithm(
    int int_vector_size, int *int_vector,
    IntFitnessFunc fitness_func,
    IntValidityFunc validity_func,
    const AlgorithmParameters &params) : _int_vector_size(int_vector_size),
                                         _int_vector(int_vector, int_vector + int_vector_size),
                                         _real_vector_size(0),
                                         _params(params),
                                         _int_fitness_func(fitness_func),
                                         _int_validity_func(validity_func ? validity_func : all_true_ints),
                                         _problem_type(ProblemType::INTEGER),
                                         _best_fitness(-std::numeric_limits<double>::infinity()),
                                         _best_int_solution(int_vector, int_vector + int_vector_size)
{
  validateParameters();
}

// Real-only constructor
GeneticAlgorithm::GeneticAlgorithm(
    int real_vector_size, double *real_vector,
    RealFitnessFunc fitness_func,
    RealValidityFunc validity_func,
    const AlgorithmParameters &params) : _int_vector_size(0),
                                         _real_vector_size(real_vector_size),
                                         _real_vector(real_vector, real_vector + real_vector_size),
                                         _params(params),
                                         _real_fitness_func(fitness_func),
                                         _real_validity_func(validity_func ? validity_func : all_true_reals),
                                         _problem_type(ProblemType::REAL),
                                         _best_fitness(-std::numeric_limits<double>::infinity()),
                                         _best_real_solution(real_vector, real_vector + real_vector_size)
{
  validateParameters();
}

// Parameter validation
void GeneticAlgorithm::validateParameters()
{
  if (_params.population_size <= 0)
  {
    throw std::invalid_argument("Population size must be positive");
  }
  if (_params.max_iterations <= 0)
  {
    throw std::invalid_argument("Max iterations must be positive");
  }
  if (_params.crossover_rate < 0.0 || _params.crossover_rate > 1.0)
  {
    throw std::invalid_argument("Crossover rate must be between 0 and 1");
  }
  if (_params.mutation_rate < 0.0 || _params.mutation_rate > 1.0)
  {
    throw std::invalid_argument("Mutation rate must be between 0 and 1");
  }

  // Set default bounds if not provided - FIXED FOR CIRCUIT PROBLEM
  if (_params.int_bounds.empty() && _int_vector_size > 0)
  {
    _params.int_bounds.resize(_int_vector_size);

    // For circuit problem: vector has size 2*n+1 where n is number of units
    // First element: feed destination (should go to units 0 to n-1)
    // Remaining 2*n elements: concentrate and tailings destinations for each unit
    //   - Can go to units (0 to n-1) or product streams (n, n+1, n+2)

    int n_units = (_int_vector_size - 1) / 2;

    // Feed destination: must point to a unit (0 to n-1)
    _params.int_bounds[0] = {0, n_units - 1};

    // Unit outputs: can point to units or product streams (0 to n+2)
    for (int i = 1; i < _int_vector_size; ++i)
    {
      _params.int_bounds[i] = {0, n_units + 2}; // 0 to n+2 inclusive
    }
  }

  // Set default real bounds if not provided (for volume parameters 0 to 1)
  if (_params.real_bounds.empty() && _real_vector_size > 0)
  {
    _params.real_bounds.resize(_real_vector_size);
    for (int i = 0; i < _real_vector_size; ++i)
    {
      _params.real_bounds[i] = {0.0, 1.0};
    }
  }

  // Validate bounds sizes
  if (_params.int_bounds.size() != static_cast<size_t>(_int_vector_size))
  {
    throw std::invalid_argument("Integer bounds size must match integer vector size");
  }
  if (_params.real_bounds.size() != static_cast<size_t>(_real_vector_size))
  {
    throw std::invalid_argument("Real bounds size must match real vector size");
  }
}

// --- Population Initialization ---

void GeneticAlgorithm::initializePopulation()
{
  _population.clear();
  _population.reserve(_params.population_size);

  int attempts = 0;
  const int max_attempts = _params.population_size * 10; // Allow multiple attempts

  for (int i = 0; i < _params.population_size && attempts < max_attempts; ++attempts)
  {
    std::vector<int> indiv_int(_int_vector_size);
    std::vector<double> indiv_real(_real_vector_size);

    // Initialize integers with bounds
    for (int j = 0; j < _int_vector_size; ++j)
    {
      int min_val = _params.int_bounds[j].first;
      int max_val = _params.int_bounds[j].second;
      indiv_int[j] = randint(min_val, max_val + 1);
    }

    // Initialize reals with bounds
    for (int j = 0; j < _real_vector_size; ++j)
    {
      double min_val = _params.real_bounds[j].first;
      double max_val = _params.real_bounds[j].second;
      indiv_real[j] = randreal(min_val, max_val);
    }

    // Check validity before adding to population
    if (validateSolution(indiv_int, indiv_real))
    {
      _population.emplace_back(indiv_int, indiv_real);
      ++i;
    }
  }

  // If we couldn't generate enough valid individuals, fill with random ones
  while (static_cast<int>(_population.size()) < _params.population_size)
  {
    std::vector<int> indiv_int(_int_vector_size);
    std::vector<double> indiv_real(_real_vector_size);

    for (int j = 0; j < _int_vector_size; ++j)
    {
      int min_val = _params.int_bounds[j].first;
      int max_val = _params.int_bounds[j].second;
      indiv_int[j] = randint(min_val, max_val + 1);
    }

    for (int j = 0; j < _real_vector_size; ++j)
    {
      double min_val = _params.real_bounds[j].first;
      double max_val = _params.real_bounds[j].second;
      indiv_real[j] = randreal(min_val, max_val);
    }

    _population.emplace_back(indiv_int, indiv_real);
  }
}

// --- Fitness and Validity ---

double GeneticAlgorithm::evaluateFitness(const std::vector<int> &int_vec, const std::vector<double> &real_vec)
{
  try
  {
    if (_problem_type == ProblemType::MIXED)
    {
      // Create copies to avoid const_cast issues
      std::vector<int> int_copy = int_vec;
      std::vector<double> real_copy = real_vec;
      return _mixed_fitness_func(int_copy.size(), int_copy.data(), real_copy.size(), real_copy.data());
    }
    else if (_problem_type == ProblemType::INTEGER)
    {
      std::vector<int> int_copy = int_vec;
      return _int_fitness_func(int_copy.size(), int_copy.data());
    }
    else
    {
      std::vector<double> real_copy = real_vec;
      return _real_fitness_func(real_copy.size(), real_copy.data());
    }
  }
  catch (...)
  {
    // Return very negative fitness for invalid solutions
    return -1e9;
  }
}

bool GeneticAlgorithm::validateSolution(const std::vector<int> &int_vec, const std::vector<double> &real_vec)
{
  try
  {
    if (_problem_type == ProblemType::MIXED)
    {
      std::vector<int> int_copy = int_vec;
      std::vector<double> real_copy = real_vec;
      return _mixed_validity_func(int_copy.size(), int_copy.data(), real_copy.size(), real_copy.data());
    }
    else if (_problem_type == ProblemType::INTEGER)
    {
      std::vector<int> int_copy = int_vec;
      return _int_validity_func(int_copy.size(), int_copy.data());
    }
    else
    {
      std::vector<double> real_copy = real_vec;
      return _real_validity_func(real_copy.size(), real_copy.data());
    }
  }
  catch (...)
  {
    return false;
  }
}

// --- Selection (Tournament/Roulette) ---

std::vector<std::pair<std::vector<int>, std::vector<double>>> GeneticAlgorithm::selectParents(
    const std::vector<std::pair<std::vector<int>, std::vector<double>>> &population,
    const std::vector<double> &fitness_scores)
{
  std::vector<std::pair<std::vector<int>, std::vector<double>>> selected;
  selected.reserve(population.size());

  // Use either tournament or roulette wheel selection based on params
  if (_params.selection_method == AlgorithmParameters::SelectionMethod::TOURNAMENT) {
    // Tournament selection (existing implementation)
    const int tournament_size = 3;

    for (int i = 0; i < _params.population_size; ++i)
    {
      int best_idx = randint(0, population.size());
      double best_fitness = fitness_scores[best_idx];

      // Tournament selection
      for (int j = 1; j < tournament_size; ++j)
      {
        int candidate_idx = randint(0, population.size());
        if (fitness_scores[candidate_idx] > best_fitness)
        {
          best_idx = candidate_idx;
          best_fitness = fitness_scores[candidate_idx];
        }
      }

      selected.push_back(population[best_idx]);
    }
  }
  else {
    // Roulette wheel selection (fitness-proportional)
    
    // Find minimum fitness (to handle negative fitness values)
    double min_fitness = *std::min_element(fitness_scores.begin(), fitness_scores.end());
    
    // Shift fitness values to be non-negative
    std::vector<double> adjusted_fitness(fitness_scores.size());
    for (size_t i = 0; i < fitness_scores.size(); ++i) {
      // Add a small constant to prevent zero probabilities
      adjusted_fitness[i] = std::max(0.0, fitness_scores[i] - min_fitness + 1e-6);
    }
    
    // Calculate sum for normalization
    double sum_fitness = std::accumulate(adjusted_fitness.begin(), adjusted_fitness.end(), 0.0);
    
    // Handle edge case if all individuals have zero fitness
    if (sum_fitness <= 0.0) {
      // Fall back to uniform selection
      for (int i = 0; i < _params.population_size; ++i) {
        int idx = randint(0, population.size());
        selected.push_back(population[idx]);
      }
      return selected;
    }
    
    // Create cumulative probability distribution
    std::vector<double> cumulative_probs(adjusted_fitness.size());
    double cumulative = 0.0;
    
    for (size_t i = 0; i < adjusted_fitness.size(); ++i) {
      cumulative += adjusted_fitness[i] / sum_fitness;
      cumulative_probs[i] = cumulative;
    }
    
    // Fix last probability to be exactly 1.0 to avoid floating point errors
    if (!cumulative_probs.empty()) {
      cumulative_probs.back() = 1.0;
    }
    
    // Select parents using roulette wheel
    for (int i = 0; i < _params.population_size; ++i) {
      double rand_val = randreal(0.0, 1.0);
      
      // Binary search to find the selected individual
      auto it = std::lower_bound(cumulative_probs.begin(), cumulative_probs.end(), rand_val);
      int selected_idx = std::distance(cumulative_probs.begin(), it);
      
      // Ensure valid index
      if (selected_idx >= static_cast<int>(population.size())) {
        selected_idx = population.size() - 1;
      }
      
      selected.push_back(population[selected_idx]);
    }
  }

  return selected;
}

// --- Crossover ---

std::pair<std::vector<int>, std::vector<double>> GeneticAlgorithm::crossover(
    const std::pair<std::vector<int>, std::vector<double>> &parent1,
    const std::pair<std::vector<int>, std::vector<double>> &parent2)
{
  // Single-point crossover for int vector (better for circuit problem)
  std::vector<int> child_int = parent1.first;
  if (child_int.size() > 1)
  {
    int crossover_point = randint(1, child_int.size());

    for (int i = crossover_point; i < static_cast<int>(child_int.size()) &&
                                  i < static_cast<int>(parent2.first.size());
         ++i)
    {
      child_int[i] = parent2.first[i];
    }
  }

  // Uniform crossover for real vector
  std::vector<double> child_real = parent1.second;
  for (size_t i = 0; i < child_real.size() && i < parent2.second.size(); ++i)
  {
    if (randreal(0, 1) < 0.5)
    {
      child_real[i] = parent2.second[i];
    }
  }

  return {child_int, child_real};
}

// Improved pair crossover function
std::pair<std::pair<std::vector<int>, std::vector<double>>,
          std::pair<std::vector<int>, std::vector<double>>>
GeneticAlgorithm::crossoverPair(
    const std::pair<std::vector<int>, std::vector<double>> &parent1,
    const std::pair<std::vector<int>, std::vector<double>> &parent2)
{
  // Single-point crossover for both children
  std::vector<int> child1_int = parent1.first;
  std::vector<int> child2_int = parent2.first;

  if (child1_int.size() > 1 && child2_int.size() > 1)
  {
    int size = std::min(child1_int.size(), child2_int.size());
    int crossover_point = randint(1, size);

    for (int i = crossover_point; i < size; ++i)
    {
      std::swap(child1_int[i], child2_int[i]);
    }
  }

  // Uniform crossover for real vectors
  std::vector<double> child1_real = parent1.second;
  std::vector<double> child2_real = parent2.second;

  size_t min_size = std::min(child1_real.size(), child2_real.size());
  for (size_t i = 0; i < min_size; ++i)
  {
    if (randreal(0, 1) < 0.5)
    {
      std::swap(child1_real[i], child2_real[i]);
    }
  }

  return {
      {child1_int, child1_real},
      {child2_int, child2_real}};
}

// --- Mutation ---

std::pair<std::vector<int>, std::vector<double>> GeneticAlgorithm::mutate(
    const std::pair<std::vector<int>, std::vector<double>> &individual)
{
  std::vector<int> mutant_int = individual.first;
  std::vector<double> mutant_real = individual.second;

  // Integer mutation with problem-specific bounds
  for (size_t i = 0; i < mutant_int.size(); ++i)
  {
    if (randreal(0, 1) < _params.mutation_rate)
    {
      int min_val = _params.int_bounds[i].first;
      int max_val = _params.int_bounds[i].second;

      // For circuit problem, use large step mutations since connections are independent
      mutant_int[i] = randint(min_val, max_val + 1);
    }
  }

  // Real mutation with clipping to bounds
  for (size_t i = 0; i < mutant_real.size(); ++i)
  {
    if (randreal(0, 1) < _params.mutation_rate)
    {
      double min_val = _params.real_bounds[i].first;
      double max_val = _params.real_bounds[i].second;

      // Gaussian mutation with adaptive standard deviation
      std::normal_distribution<double> normal(0.0, 0.1);
      double new_val = mutant_real[i] + normal(rng);
      mutant_real[i] = std::clamp(new_val, min_val, max_val);
    }
  }

  return {mutant_int, mutant_real};
}

// --- Diversity Calculation ---
double GeneticAlgorithm::calculateDiversity() const
{
  if (_population.empty())
    return 0.0;

  // Use hamming distance for integers, euclidean for reals
  double total_distance = 0.0;
  int comparisons = 0;

  // #pragma omp parallel for reduction(+ : total_distance, comparisons)
  for (size_t i = 0; i < _population.size(); ++i)
  {
    for (size_t j = i + 1; j < _population.size(); ++j)
    {
      // Integer diversity (normalized hamming distance)
      int different_ints = 0;
      for (size_t k = 0; k < _population[i].first.size(); ++k)
      {
        if (_population[i].first[k] != _population[j].first[k])
        {
          different_ints++;
        }
      }
      double int_diversity = _int_vector_size > 0 ? static_cast<double>(different_ints) / _int_vector_size : 0.0;

      // Real diversity (normalized euclidean distance)
      double real_distance = 0.0;
      if (_real_vector_size > 0)
      {
        for (size_t k = 0; k < _population[i].second.size(); ++k)
        {
          double diff = _population[i].second[k] - _population[j].second[k];
          real_distance += diff * diff;
        }
        real_distance = std::sqrt(real_distance) / _real_vector_size;
      }

      total_distance += int_diversity + real_distance;
      comparisons++;
    }
  }

  return comparisons > 0 ? total_distance / comparisons : 0.0;
}

// --- Main Optimization Loop ---

int GeneticAlgorithm::optimize()
{
  try
  {
    initializePopulation();
    _best_fitness = -std::numeric_limits<double>::infinity();

    for (int gen = 0; gen < _params.max_iterations; ++gen)
    {
      std::vector<double> fitness_scores(_params.population_size);
      int valid_count = 0;

      // Evaluate fitness and count valid solutions
      for (int i = 0; i < _params.population_size; ++i)
      {
        auto &indiv = _population[i];
        if (!validateSolution(indiv.first, indiv.second))
        {
          fitness_scores[i] = -1e9; // Large penalty for invalid solutions
        }
        else
        {
          fitness_scores[i] = evaluateFitness(indiv.first, indiv.second);
          ++valid_count;
        }
      }

      // Find best individual in current generation
      int best_idx = std::distance(fitness_scores.begin(),
                                   std::max_element(fitness_scores.begin(), fitness_scores.end()));
      auto best_indiv = _population[best_idx];
      double best_score = fitness_scores[best_idx];

      // Update global best
      if (best_score > _best_fitness)
      {
        _best_fitness = best_score;
        _best_metrics.clear();
        for (double v : best_indiv.second)
        {
          _best_metrics.push_back(v);
        }
        _best_int_solution = best_indiv.first;
        _best_real_solution = best_indiv.second;
      }

      // Early termination if no valid solutions found
      if (valid_count == 0)
      {
        if (_params.verbose)
        {
          std::cout << "No valid solutions found in generation " << (gen + 1) << std::endl;
        }
        continue;
      }

      // Selection
      auto parents = selectParents(_population, fitness_scores);

      // Create next generation
      std::vector<std::pair<std::vector<int>, std::vector<double>>> next_pop;
      next_pop.reserve(_params.population_size);

      // Elitism: keep the best individual
      next_pop.push_back(best_indiv);

      // Generate offspring until population is full
      while (static_cast<int>(next_pop.size()) < _params.population_size)
      {
        // Select two different parents
        int p1 = randint(0, parents.size());
        int p2 = randint(0, parents.size());

        if (parents.size() > 1)
        {
          while (p1 == p2)
          {
            p2 = randint(0, parents.size());
          }
        }

        auto child1 = parents[p1];
        auto child2 = parents[p2];

        // Apply crossover
        if (randreal(0, 1) < _params.crossover_rate)
        {
          auto [crossed1, crossed2] = crossoverPair(parents[p1], parents[p2]);
          child1 = crossed1;
          child2 = crossed2;
        }

        // Apply mutation
        child1 = mutate(child1);
        child2 = mutate(child2);

        // Add only valid children to next generation
        if (validateSolution(child1.first, child1.second))
        {
          next_pop.push_back(child1);
        }

        if (static_cast<int>(next_pop.size()) < _params.population_size &&
            validateSolution(child2.first, child2.second))
        {
          next_pop.push_back(child2);
        }
      }

      _population = std::move(next_pop);

      // Progress reporting
      if (_params.verbose)
      {
        double diversity = calculateDiversity();
        std::cout << "Generation " << (gen + 1)
                  << ", Best Fitness: " << _best_fitness
                  << ", Diversity: " << diversity
                  << ", Valid: " << valid_count << "/" << _params.population_size
                  << std::endl;
      }
    }

    // Copy best solution to output arrays
    for (int i = 0; i < _int_vector_size; ++i)
    {
      _int_vector[i] = _best_int_solution[i];
    }
    for (int i = 0; i < _real_vector_size; ++i)
    {
      _real_vector[i] = _best_real_solution[i];
    }

    return 0;
  }
  catch (const std::exception &e)
  {
    std::cerr << "Error in optimize(): " << e.what() << std::endl;
    return -1;
  }
}

double GeneticAlgorithm::getBestFitness() const
{
  return _best_fitness;
}

std::vector<double> GeneticAlgorithm::getBestMetrics() const
{
  return _best_metrics;
}

std::vector<int> GeneticAlgorithm::getBestIntSolution() const
{
  return _best_int_solution;
}

std::vector<double> GeneticAlgorithm::getBestRealSolution() const
{
  return _best_real_solution;
}