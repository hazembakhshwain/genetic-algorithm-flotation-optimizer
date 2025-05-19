#include <iostream>
#include "Genetic_Algorithm.h"

// This answer vector is used in the test function
int int_test_answer[11] = {2, 1, 1, 2, 0, 2, 3, 0, 4, 4, 1};
double real_test_answer[6] = {2.0, 1.0, 1.0, 2.0, 0.0, 2.0};

int main() {
    // Define test vectors
    int int_vector_size = 11;
    int real_vector_size = 6;
    
    // Create vectors to hold genetic encoding
    int* int_vector1 = new int[int_vector_size]{0, 1, 1, 2, 2, 3, 3, 0, 1, 0, 4};
    double* real_vector = new double[real_vector_size]{0.0, 1.0, 2.0, 3.0, 4.0, 5.0};
    
    // Define algorithm parameters
    GeneticAlgorithm::AlgorithmParameters params;
    params.max_iterations = 1000;
    params.population_size = 100;
    params.mutation_rate = 0.1;
    params.crossover_rate = 0.8;
    
    // Define fitness functions as lambdas
    auto int_fitness_func = [](int int_size, int* int_vec, int real_size, double* real_vec) -> double {
        double result = 0;
        for (int i = 0; i < int_size/sizeof(int); i++) {
            result += (int_vec[i] - int_test_answer[i]) * (int_vec[i] - int_test_answer[i]);
        }
        return result;
    };
    
    auto real_fitness_func = [](int int_size, int* int_vec, int real_size, double* real_vec) -> double {
        double result = 0;
        for (int i = 0; i < real_size/sizeof(double); i++) {
            result += (real_vec[i] - real_test_answer[i]) * (real_vec[i] - real_test_answer[i]);
        }
        return result;
    };
    
    // Simple validity function (all values are valid)
    auto validity_func = [](int int_size, int* int_vec, int real_size, double* real_vec) -> bool {
        return true;
    };
    
    std::cout << "Testing integer vector optimization..." << std::endl;
    
    // Create genetic algorithm for integer optimization
    GeneticAlgorithm int_ga(int_vector_size, int_vector1, 0, nullptr, 
                         int_fitness_func, validity_func, params);
    
    // Run optimization
    int return_code = int_ga.optimize();
    
    if (return_code != 0) {
        std::cout << "Integer optimization failed!" << std::endl;
        delete[] int_vector1;
        delete[] real_vector;
        return return_code;
    }
    
    std::cout << "Optimum integer vector found." << std::endl;
    
    // Test real vector optimization
    std::cout << "Testing real vector optimization..." << std::endl;
    
    // Create genetic algorithm for real optimization
    GeneticAlgorithm real_ga(0, nullptr, real_vector_size, real_vector, 
                          real_fitness_func, validity_func, params);
    
    return_code = real_ga.optimize();
    
    if (return_code != 0) {
        std::cout << "Real optimization failed!" << std::endl;
        delete[] int_vector1;
        delete[] real_vector;
        return return_code;
    }
    
    std::cout << "Optimum real vector found." << std::endl;
    
    // Clean up memory
    delete[] int_vector1;
    delete[] real_vector;
    
    return 0;
}