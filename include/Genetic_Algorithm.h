/** Header for the Genetic Algorithm library
 *
*/

#pragma once
#include <vector>
#include <functional>

class GeneticAlgorithm {
public:
    // Algorithm parameters structure
    struct AlgorithmParameters {
        int max_iterations;
        int population_size;
        double mutation_rate;
        double crossover_rate;
        
        // Configurable bounds for initialization and mutation
        std::vector<std::pair<int, int>> int_bounds;        // (min, max) for each int gene
        std::vector<std::pair<double, double>> real_bounds; // (min, max) for each real gene
        
        // Optional verbose output
        bool verbose;

        // Selection method for parent selection
        enum class SelectionMethod {
            TOURNAMENT,
            ROULETTE
        } selection_method;

        AlgorithmParameters(
            int max_iter = 1000,
            int pop_size = 100,
            double mut_rate = 0.1,
            double cross_rate = 0.8,
            bool verb = false
        ) : max_iterations(max_iter),
            population_size(pop_size),
            mutation_rate(mut_rate),
            crossover_rate(cross_rate),
            verbose(verb),
            selection_method(SelectionMethod::TOURNAMENT) {}
    };

    // Type definitions for fitness and validity functions
    using IntFitnessFunc = std::function<double(int, int*)>;
    using RealFitnessFunc = std::function<double(int, double*)>;
    using MixedFitnessFunc = std::function<double(int, int*, int, double*)>;

    using IntValidityFunc = std::function<bool(int, int*)>;
    using RealValidityFunc = std::function<bool(int, double*)>;
    using MixedValidityFunc = std::function<bool(int, int*, int, double*)>;

    // Constructors for different types of optimization problems
    GeneticAlgorithm(
        int int_vector_size, 
        int* int_vector,
        int real_vector_size, 
        double* real_vector,
        MixedFitnessFunc fitness_func,
        MixedValidityFunc validity_func = nullptr,
        const AlgorithmParameters& params = AlgorithmParameters()
    );

    GeneticAlgorithm(
        int int_vector_size, 
        int* int_vector,
        IntFitnessFunc fitness_func,
        IntValidityFunc validity_func = nullptr,
        const AlgorithmParameters& params = AlgorithmParameters()
    );

    GeneticAlgorithm(
        int real_vector_size, 
        double* real_vector,
        RealFitnessFunc fitness_func,
        RealValidityFunc validity_func = nullptr,
        const AlgorithmParameters& params = AlgorithmParameters()
    );

    // Run the optimization algorithm
    int optimize();

    // Get best solution and fitness
    double getBestFitness() const;
    std::vector<double> getBestMetrics() const;
    
    // New methods to get the best solutions
    std::vector<int> getBestIntSolution() const;
    std::vector<double> getBestRealSolution() const;

private:
    // Internal helper methods
    void initializePopulation();
    std::vector<std::pair<std::vector<int>, std::vector<double>>> selectParents(
        const std::vector<std::pair<std::vector<int>, std::vector<double>>>& population,
        const std::vector<double>& fitness_scores
    );
    std::pair<std::vector<int>, std::vector<double>> crossover(
        const std::pair<std::vector<int>, std::vector<double>>& parent1,
        const std::pair<std::vector<int>, std::vector<double>>& parent2
    );
    std::pair<std::pair<std::vector<int>, std::vector<double>>, 
              std::pair<std::vector<int>, std::vector<double>>> 
    crossoverPair(
        const std::pair<std::vector<int>, std::vector<double>>& parent1,
        const std::pair<std::vector<int>, std::vector<double>>& parent2
    );
    std::pair<std::vector<int>, std::vector<double>> mutate(
        const std::pair<std::vector<int>, std::vector<double>>& individual
    );
    bool validateSolution(const std::vector<int>& int_vec, const std::vector<double>& real_vec);
    double evaluateFitness(const std::vector<int>& int_vec, const std::vector<double>& real_vec);
    
    // New helper methods
    void validateParameters();
    double calculateDiversity() const;

    // Member variables
    int _int_vector_size;
    std::vector<int> _int_vector;
    int _real_vector_size;
    std::vector<double> _real_vector;
    AlgorithmParameters _params;
    
    MixedFitnessFunc _mixed_fitness_func;
    IntFitnessFunc _int_fitness_func;
    RealFitnessFunc _real_fitness_func;
    
    MixedValidityFunc _mixed_validity_func;
    IntValidityFunc _int_validity_func;
    RealValidityFunc _real_validity_func;
    
    double _best_fitness;
    std::vector<double> _best_metrics;
    
    // Store the best solutions found
    std::vector<int> _best_int_solution;
    std::vector<double> _best_real_solution;

    std::vector<std::pair<std::vector<int>, std::vector<double>>> _population;
    
    // Type of problem being solved (integer, real, or mixed)
    enum class ProblemType { INTEGER, REAL, MIXED } _problem_type;
};

// Default validity checking functions (defined externally)
bool all_true(int int_vector_size, int* int_vector, int real_vector_size, double* real_vector);
bool all_true_ints(int int_vector_size, int* vector);
bool all_true_reals(int real_vector_size, double* vector);
