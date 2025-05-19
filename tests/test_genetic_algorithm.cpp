#include <iostream>
#include <cmath>
#include "Genetic_Algorithm.h"

// Answer vectors
int int_test_answer[11] = {2, 1, 1, 2, 0, 2, 3, 0, 4, 4, 1};
double real_test_answer[6] = {1.0, 1.0, 1.0, 1.0, 0.0, 1.0};

int main() {
    const int int_vector_size = 11;
    const int real_vector_size = 6;

    int* int_vector1 = new int[int_vector_size]{0, 1, 1, 2, 2, 3, 3, 0, 1, 0, 4};
    double* real_vector = new double[real_vector_size]{1.0, 1.0, 1.0, 1.0, 1.0, 1.0};

    // Fitness functions
    auto int_fitness = [](int n, int* vec) -> double {
        double err = 0;
        for (int i = 0; i < n; ++i) err += std::pow(vec[i] - int_test_answer[i], 2);
        return -err;
    };
    auto real_fitness = [](int n, double* vec) -> double {
        double err = 0;
        for (int i = 0; i < n; ++i) err += std::pow(vec[i] - real_test_answer[i], 2);
        return -err;
    };
    auto mixed_fitness = [](int n1, int* v1, int n2, double* v2) -> double {
        double err = 0;
        for (int i = 0; i < n1; ++i) err += std::pow(v1[i] - int_test_answer[i], 2);
        for (int i = 0; i < n2; ++i) err += std::pow(v2[i] - real_test_answer[i], 2);
        return -err;
    };

    // Validity functions
    auto valid_int = [](int, int*) -> bool { return true; };
    auto valid_real = [](int, double*) -> bool { return true; };
    auto valid_mixed = [](int, int*, int, double*) -> bool { return true; };

    // ---------------- Integer Test ----------------
    std::cout << "\n>>> Running Integer Optimization Test\n";
    GeneticAlgorithm::AlgorithmParameters int_params;
    int_params.population_size = 50;
    int_params.max_iterations = 100;
    int_params.mutation_rate = 0.1;
    int_params.crossover_rate = 0.9;
    int_params.verbose = true;
    for (int i = 0; i < int_vector_size; ++i) int_params.int_bounds.emplace_back(0, 4);

    GeneticAlgorithm int_ga(int_vector_size, int_vector1, int_fitness, valid_int, int_params);
    int result = int_ga.optimize();
    if (result == 0) {
        std::cout << "✅ Integer Optimization Success. Best Fitness: " << int_ga.getBestFitness() << "\nInt: ";
        for (int v : int_ga.getBestIntSolution()) std::cout << v << " ";
        std::cout << "\n";
    } else {
        std::cerr << "❌ Integer Optimization Failed.\n";
    }

    // ---------------- Real Test ----------------
    std::cout << "\n>>> Running Real Optimization Test\n";
    GeneticAlgorithm::AlgorithmParameters real_params;
    real_params.population_size = 50;
    real_params.max_iterations = 100;
    real_params.mutation_rate = 0.1;
    real_params.crossover_rate = 0.9;
    real_params.verbose = true;
    for (int i = 0; i < real_vector_size; ++i) real_params.real_bounds.emplace_back(0.0, 5.0);

    GeneticAlgorithm real_ga(real_vector_size, real_vector, real_fitness, valid_real, real_params);
    result = real_ga.optimize();
    if (result == 0) {
        std::cout << "✅ Real Optimization Success. Best Fitness: " << real_ga.getBestFitness() << "\nReal: ";
        for (double v : real_ga.getBestRealSolution()) std::cout << v << " ";
        std::cout << "\n";
    } else {
        std::cerr << "❌ Real Optimization Failed.\n";
    }

    // ---------------- Mixed Test ----------------
    std::cout << "\n>>> Running Mixed Optimization Test\n";
    GeneticAlgorithm::AlgorithmParameters mixed_params;
    mixed_params.population_size = 50;
    mixed_params.max_iterations = 100;
    mixed_params.mutation_rate = 0.1;
    mixed_params.crossover_rate = 0.9;
    mixed_params.verbose = true;
    for (int i = 0; i < int_vector_size; ++i) mixed_params.int_bounds.emplace_back(0, 4);
    for (int i = 0; i < real_vector_size; ++i) mixed_params.real_bounds.emplace_back(0.0, 5.0);

    GeneticAlgorithm mixed_ga(
        int_vector_size, int_vector1,
        real_vector_size, real_vector,
        mixed_fitness, valid_mixed, mixed_params
    );
    result = mixed_ga.optimize();
    if (result == 0) {
        std::cout << "✅ Mixed Optimization Success. Best Fitness: " << mixed_ga.getBestFitness()
                  << "\nInt: ";
        for (int v : mixed_ga.getBestIntSolution()) std::cout << v << " ";
        std::cout << "\nReal: ";
        for (double v : mixed_ga.getBestRealSolution()) std::cout << v << " ";
        std::cout << "\n";
    } else {
        std::cerr << "❌ Mixed Optimization Failed.\n";
    }

    // Cleanup
    delete[] int_vector1;
    delete[] real_vector;

    return 0;
}
