#include <iostream>
#include "CUnit.h"
#include "CCircuit.h"
#include "CSimulator.h"
#include "Genetic_Algorithm.h"

int main(int argc, char* argv[]) {
    // === Configuration ===
    int num_units = 10;
    int int_vector_size = 2 * num_units + 1;

    // Simulator parameters
    Simulator_Parameters simulator_parameters;
    simulator_parameters.tolerance = 0.01;
    simulator_parameters.max_iterations = 1000;

    // === GA Parameter Setup ===
    GeneticAlgorithm::AlgorithmParameters params;
    params.max_iterations = 200;
    params.population_size = 50;
    params.mutation_rate = 0.1;
    params.crossover_rate = 0.8;
    params.verbose = true;

    for (int i = 0; i < int_vector_size; ++i)
        params.int_bounds.emplace_back(0, num_units + 2);  // [0, ..., n+2]

    // === Seed vector (can be randomized) ===
    int* int_vector = new int[int_vector_size];
    for (int i = 0; i < int_vector_size; ++i) int_vector[i] = 0;

    // === Fitness Function ===
    auto fitness_func = [&simulator_parameters](int n, int* vec, int, double*) -> double {
        return circuit_performance(n, vec, simulator_parameters);
    };

    // === Validity Function ===
    auto validity_func = [](int n, int* vec, int, double*) -> bool {
        Circuit circuit(n, vec);  // Create a temporary Circuit object
        return circuit.check_validity(n, vec);
    };

    // === Launch GA ===
    GeneticAlgorithm ga(
        int_vector_size, int_vector,
        0, nullptr,  // No real values used
        fitness_func, validity_func, params
    );

    int result = ga.optimize();
    if (result == 0) {
        std::cout << "[Success] Best Fitness: " << ga.getBestFitness() << "\n";
        std::cout << "Best circuit vector: ";
        for (int v : ga.getBestIntSolution()) std::cout << v << " ";
        std::cout << "\n";
    } else {
        std::cerr << "[Failure] Genetic algorithm did not converge.\n";
    }

    // === Cleanup ===
    delete[] int_vector;

    return 0;
}