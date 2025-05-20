#include <iostream>
#include <iomanip>
#include <vector>
#include <cmath>
#include <cstring>

#include "Genetic_Algorithm.h"
#include "CCircuit.h"
#include "CSimulator.h"
#include "Config.h"

// Wrapper function for circuit validity checking
bool CircuitValidityWrapper(int vector_size, int* circuit_vector) {
    // Calculate number of units from vector size (2N + 1)
    int num_units = (vector_size - 1) / 2;
    
    // Create circuit object with appropriate number of units
    Circuit circuit(num_units);
    
    // Use the circuit's validity checker
    return circuit.check_validity(vector_size, circuit_vector);
}

// Wrapper function for circuit performance evaluation
double CircuitPerformanceWrapper(int vector_size, int* circuit_vector) {
    // Set simulator parameters
    Simulator_Parameters params = {
        1e-6,  // convergence tolerance
        1000   // max iterations
    };
    
    // Use the simulator's performance evaluation function
    return circuit_performance(vector_size, circuit_vector, params);
}

// Helper function to print circuit analysis
void PrintCircuitAnalysis(const std::vector<int>& circuit_vector, 
                         const std::vector<double>& volumes,
                         double fitness, int num_units) {
    std::cout << "\n=== Circuit Analysis ===\n";
    std::cout << "Feed destination: Unit " << circuit_vector[0] << "\n";
    std::cout << "Fitness (£/s): " << std::fixed << std::setprecision(2) << fitness << "\n\n";
    
    std::cout << "Unit Connections:\n";
    for (int i = 0; i < num_units; i++) {
        int conc_dest = circuit_vector[1 + 2*i];
        int tails_dest = circuit_vector[2 + 2*i];
        
        std::cout << "Unit " << i << " (V=" << std::setprecision(1) << volumes[i] << "m³): ";
        
        // Concentrate destination
        if (conc_dest == num_units) {
            std::cout << "Conc → Palusznium Product, ";
        } else if (conc_dest == num_units + 1) {
            std::cout << "Conc → Gormanium Product, ";
        } else if (conc_dest == num_units + 2) {
            std::cout << "Conc → Tailings, ";
        } else {
            std::cout << "Conc → Unit " << conc_dest << ", ";
        }
        
        // Tailings destination
        if (tails_dest == num_units) {
            std::cout << "Tails → Palusznium Product\n";
        } else if (tails_dest == num_units + 1) {
            std::cout << "Tails → Gormanium Product\n";
        } else if (tails_dest == num_units + 2) {
            std::cout << "Tails → Tailings\n";
        } else {
            std::cout << "Tails → Unit " << tails_dest << "\n";
        }
    }
}

int main() {
    std::cout << "=== Mineral Processing Circuit Optimization with GA ===\n";
    
    // Load configuration from file
    Config config = Config::LoadFromFile("../Config.txt");
    
    // Set number of units for the circuit
    const int num_units = 6;
    const int int_vector_size = 2 * num_units + 1; // 13 integers for 6 units
    const int real_vector_size = num_units;        // 6 volume parameters
    
    // Initialize with a valid starting configuration
    int* initial_circuit = new int[int_vector_size] {
        0,                    // Feed to Unit 0
        1, num_units + 2,     // Unit 0: Conc → Unit 1, Tails → Tailings
        2, num_units + 2,     // Unit 1: Conc → Unit 2, Tails → Tailings  
        num_units, num_units + 1, // Unit 2: Conc → Palusznium, Tails → Gormanium
        3, 5,                 // Unit 3: Conc → Unit 3, Tails → Unit 5
        4, num_units + 2,     // Unit 4: Conc → Unit 4, Tails → Tailings
        num_units, num_units + 1  // Unit 5: Conc → Palusznium, Tails → Gormanium
    };
    
    // Run the fixed volume circuit optimization
    std::cout << ">>> Running Fixed Volume Circuit Optimization\n";
    GeneticAlgorithm::AlgorithmParameters fixed_params;
    fixed_params.population_size = config.population_size;
    fixed_params.max_iterations = config.GA_max_iterations;
    fixed_params.mutation_rate = config.mutation_rate;
    fixed_params.crossover_rate = config.crossover_rate;
    fixed_params.verbose = false;
    
    // Set integer bounds
    for (int i = 0; i < int_vector_size; ++i) {
        if (i == 0) {
            // Feed destination: only to units (0 to num_units-1)
            fixed_params.int_bounds.emplace_back(0, num_units - 1);
        } else {
            // Unit outputs: to units or products (0 to num_units+2)
            fixed_params.int_bounds.emplace_back(0, num_units + 2);
        }
    }
    
    // Initialize and run genetic algorithm for fixed volume optimization
    GeneticAlgorithm fixed_ga(int_vector_size, initial_circuit, 
                            CircuitPerformanceWrapper, 
                            CircuitValidityWrapper, fixed_params);
    
    int result = fixed_ga.optimize();
    if (result == 0) {
        std::cout << "✅ Fixed Volume Optimization Success!\n";
        auto best_circuit = fixed_ga.getBestIntSolution();
        double best_fitness = fixed_ga.getBestFitness();
        
        // Create fixed volumes for analysis (10.0 m³ per unit)
        std::vector<double> fixed_volumes(num_units, 10.0);
        PrintCircuitAnalysis(best_circuit, fixed_volumes, best_fitness, num_units);
        
        // Copy best solution for variable volume optimization
        std::memcpy(initial_circuit, best_circuit.data(), int_vector_size * sizeof(int));
    } else {
        std::cerr << "❌ Fixed Volume Optimization Failed with code: " << result << "\n";
    }
    
    // Cleanup
    delete[] initial_circuit;
    
    std::cout << "\n=== Optimization Complete ===\n";
    return 0;
}