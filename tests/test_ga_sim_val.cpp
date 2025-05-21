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

// Function for variable volume optimization
double VariableVolumeCircuitFitness(int int_vector_size, int* circuit_vector,
                                   int real_vector_size, double* volume_params) {
    // First check validity
    if (!CircuitValidityWrapper(int_vector_size, circuit_vector)) {
        return -24000.0; // Worst possible fitness for invalid circuit
    }
    
    // Calculate number of units
    int num_units = (int_vector_size - 1) / 2;
    
    // Create simulator parameters with volumes
    Simulator_Parameters params = {
        1e-6,            // convergence tolerance
        1000,            // max iterations
    };
    
    return circuit_performance(int_vector_size, circuit_vector,
                                 real_vector_size, volume_params, params);
}

// Validity check for mixed optimization
bool MixedValidityCheck(int int_vector_size, int* circuit_vector,
                       int real_vector_size, double* volume_params) {
    return CircuitValidityWrapper(int_vector_size, circuit_vector);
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
    
    // Now run the variable volume optimization
    std::cout << "\n>>> Running Variable Volume Circuit Optimization\n";
    
    // Initialize with mid-range volumes (β = 0.5 → V = 11.25 m³ each)
    double* initial_volumes = new double[real_vector_size];
    for (int i = 0; i < real_vector_size; i++) {
        initial_volumes[i] = 0.5;  // Start with middle volume parameter
    }
    
    GeneticAlgorithm::AlgorithmParameters variable_params;
    variable_params.population_size = config.population_size;
    variable_params.max_iterations = config.GA_max_iterations;
    variable_params.mutation_rate = config.mutation_rate;
    variable_params.crossover_rate = config.crossover_rate;
    variable_params.verbose = false;
    // variable_params.convergence_threshold = 1e-6;
    // variable_params.convergence_generations = 10;
    
    // Set integer bounds (same as before)
    for (int i = 0; i < int_vector_size; ++i) {
        if (i == 0) {
            variable_params.int_bounds.emplace_back(0, num_units - 1);
        } else {
            variable_params.int_bounds.emplace_back(0, num_units + 2);
        }
    }
    
    // Set real bounds: volume parameters β ∈ [0, 1]
    for (int i = 0; i < real_vector_size; ++i) {
        variable_params.real_bounds.emplace_back(0.0, 1.0);
    }
    
    // Initialize and run genetic algorithm for variable volume optimization
    GeneticAlgorithm variable_ga(
        int_vector_size, initial_circuit,
        real_vector_size, initial_volumes,
        VariableVolumeCircuitFitness, MixedValidityCheck, variable_params
    );
    
    result = variable_ga.optimize();
    if (result == 0) {
        std::cout << "✅ Variable Volume Optimization Success!\n";
        auto best_circuit = variable_ga.getBestIntSolution();
        auto best_volumes_params = variable_ga.getBestRealSolution();
        double best_fitness = variable_ga.getBestFitness();
        
        // Convert volume parameters to actual volumes
        std::vector<double> best_volumes(num_units);
        const double V_min = 2.5, V_max = 20.0;
        for (int i = 0; i < num_units; i++) {
            best_volumes[i] = V_min + (V_max - V_min) * best_volumes_params[i];
        }
        
        PrintCircuitAnalysis(best_circuit, best_volumes, best_fitness, num_units);
        
        std::cout << "\nVolume Parameters (β):\n";
        for (int i = 0; i < num_units; i++) {
            std::cout << "Unit " << i << ": β=" << std::setprecision(3) 
                      << best_volumes_params[i] << " → V=" << std::setprecision(1) 
                      << best_volumes[i] << " m³\n";
        }
    } else {
        std::cerr << "❌ Variable Volume Optimization Failed with code: " << result << "\n";
    }
    
    // Cleanup
    delete[] initial_circuit;
    delete[] initial_volumes;
    
    std::cout << "\n=== Optimization Complete ===\n";
    return 0;
}