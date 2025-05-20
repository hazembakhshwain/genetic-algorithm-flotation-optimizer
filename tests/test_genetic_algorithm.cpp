#include <iostream>
#include <cmath>
#include "Genetic_Algorithm.h"

#include <vector>
#include <cmath>
#include <algorithm>
#include <unordered_set>
#include <iomanip>
#include <cstring>
#include "Config.h"

// Physical parameters from the appendix
const double k_palusznium = 0.008;  // s^-1
const double k_gormanium = 0.004;   // s^-1
const double k_waste = 0.0005;      // s^-1
const double density = 3000.0;      // kg/m^3
const double solid_fraction = 0.1;  // 10%
const double unit_volume = 10.0;    // m^3 (for fixed case)
const double min_flow_rate = 1e-10; // kg/s to prevent overflow

// Economic parameters
const double palusznium_price = 120.0;   // £/kg in palusznium stream
const double gormanium_price = 80.0;     // £/kg in gormanium stream
const double palusznium_penalty = -20.0; // £/kg of gormanium in palusznium stream
const double waste_penalty_p = -300.0;   // £/kg of waste in palusznium stream
const double waste_penalty_g = -25.0;    // £/kg of waste in gormanium stream

struct Stream {
    double palusznium;
    double gormanium;
    double waste;
};

struct Unit {
    Stream feed;
    Stream concentrate;
    Stream tailings;
    int conc_dest;
    int tails_dest;
};

double CalculateResidenceTime(const Stream& feed) {
    double total_mass = feed.palusznium + feed.gormanium + feed.waste;
    if (total_mass < min_flow_rate) return 1e10; // Very large residence time for tiny flows
    
    double volumetric_flow = total_mass / density;
    double residence_time = solid_fraction * unit_volume / volumetric_flow;
    return residence_time;
}

void CalculateUnitOutputs(Unit& unit) {
    double tau = CalculateResidenceTime(unit.feed);
    
    // Calculate recoveries for each component
    double R_p_c = (k_palusznium * tau) / (1 + k_palusznium * tau);
    double R_g_c = (k_gormanium * tau) / (1 + k_gormanium * tau);
    double R_w_c = (k_waste * tau) / (1 + k_waste * tau);
    
    // Calculate output streams
    unit.concentrate.palusznium = unit.feed.palusznium * R_p_c;
    unit.concentrate.gormanium = unit.feed.gormanium * R_g_c;
    unit.concentrate.waste = unit.feed.waste * R_w_c;
    
    unit.tailings.palusznium = unit.feed.palusznium - unit.concentrate.palusznium;
    unit.tailings.gormanium = unit.feed.gormanium - unit.concentrate.gormanium;
    unit.tailings.waste = unit.feed.waste - unit.concentrate.waste;
}

double Evaluate_Circuit(int vector_size, int* circuit_vector, 
                      int parameter_size, double* parameters,
                      double tolerance, int max_iterations) {
    // Extract number of units (n) from vector size (2n + 1)
    int num_units = (vector_size - 1) / 2;
    
    // Initialize units
    std::vector<Unit> units(num_units);
    
    // Set up connections from circuit_vector
    int feed_dest = circuit_vector[0];
    for (int i = 0; i < num_units; i++) {
        units[i].conc_dest = circuit_vector[1 + 2*i];
        units[i].tails_dest = circuit_vector[2 + 2*i];
    }
    
    // Initialize streams
    Stream palusznium_product = {0, 0, 0};
    Stream gormanium_product = {0, 0, 0};
    Stream tailings_product = {0, 0, 0};
    
    // Main iteration loop
    for (int iter = 0; iter < max_iterations; iter++) {
        // Store old feed values for convergence check
        std::vector<Stream> old_feeds(num_units);
        for (int i = 0; i < num_units; i++) {
            old_feeds[i] = units[i].feed;
            units[i].feed = {0, 0, 0}; // Reset feeds for new iteration
        }
        
        // Reset product streams
        palusznium_product = {0, 0, 0};
        gormanium_product = {0, 0, 0};
        tailings_product = {0, 0, 0};
        
        // Set feed to initial unit
        if (feed_dest >= 0 && feed_dest < num_units) {
            units[feed_dest].feed.palusznium += 8.0;   // kg/s from specs
            units[feed_dest].feed.gormanium += 12.0;   // kg/s from specs
            units[feed_dest].feed.waste += 80.0;       // kg/s from specs
        } else {
            // Invalid feed destination - return worst case
            return waste_penalty_p * 80.0;
        }
        
        // Process all units
        for (int i = 0; i < num_units; i++) {
            CalculateUnitOutputs(units[i]);
            
            // Route concentrate stream
            if (units[i].conc_dest == num_units) {
                palusznium_product.palusznium += units[i].concentrate.palusznium;
                palusznium_product.gormanium += units[i].concentrate.gormanium;
                palusznium_product.waste += units[i].concentrate.waste;
            } 
            else if (units[i].conc_dest == num_units + 1) {
                gormanium_product.palusznium += units[i].concentrate.palusznium;
                gormanium_product.gormanium += units[i].concentrate.gormanium;
                gormanium_product.waste += units[i].concentrate.waste;
            }
            else if (units[i].conc_dest == num_units + 2) {
                tailings_product.palusznium += units[i].concentrate.palusznium;
                tailings_product.gormanium += units[i].concentrate.gormanium;
                tailings_product.waste += units[i].concentrate.waste;
            }
            else if (units[i].conc_dest >= 0 && units[i].conc_dest < num_units) {
                units[units[i].conc_dest].feed.palusznium += units[i].concentrate.palusznium;
                units[units[i].conc_dest].feed.gormanium += units[i].concentrate.gormanium;
                units[units[i].conc_dest].feed.waste += units[i].concentrate.waste;
            }
            
            // Route tailings stream
            if (units[i].tails_dest == num_units) {
                palusznium_product.palusznium += units[i].tailings.palusznium;
                palusznium_product.gormanium += units[i].tailings.gormanium;
                palusznium_product.waste += units[i].tailings.waste;
            } 
            else if (units[i].tails_dest == num_units + 1) {
                gormanium_product.palusznium += units[i].tailings.palusznium;
                gormanium_product.gormanium += units[i].tailings.gormanium;
                gormanium_product.waste += units[i].tailings.waste;
            }
            else if (units[i].tails_dest == num_units + 2) {
                tailings_product.palusznium += units[i].tailings.palusznium;
                tailings_product.gormanium += units[i].tailings.gormanium;
                tailings_product.waste += units[i].tailings.waste;
            }
            else if (units[i].tails_dest >= 0 && units[i].tails_dest < num_units) {
                units[units[i].tails_dest].feed.palusznium += units[i].tailings.palusznium;
                units[units[i].tails_dest].feed.gormanium += units[i].tailings.gormanium;
                units[units[i].tails_dest].feed.waste += units[i].tailings.waste;
            }
        }
        
        // Check convergence
        bool converged = true;
        for (int i = 0; i < num_units; i++) {
            double total_old = old_feeds[i].palusznium + old_feeds[i].gormanium + old_feeds[i].waste;
            double total_new = units[i].feed.palusznium + units[i].feed.gormanium + units[i].feed.waste;
            
            if (total_old > min_flow_rate || total_new > min_flow_rate) {
                double rel_diff = std::abs(total_new - total_old) / std::max(total_old, total_new);
                if (rel_diff > tolerance) {
                    converged = false;
                    break;
                }
            }
        }
        
        if (converged) {
            break;
        }
    }
    
    // Calculate economic value
    double palusznium_value = palusznium_product.palusznium * palusznium_price +
                             palusznium_product.gormanium * palusznium_penalty +
                             palusznium_product.waste * waste_penalty_p;
    
    double gormanium_value = gormanium_product.gormanium * gormanium_price +
                            gormanium_product.waste * waste_penalty_g;
    
    // Operating cost (fixed volume case)
    double total_volume = num_units * unit_volume;
    double operating_cost;
    if (total_volume < 150.0) {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0);
    } else {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0) + 
                         1000.0 * std::pow(total_volume - 150.0, 2.0);
    }
    
    // Total fitness is the profit per second
    return palusznium_value + gormanium_value - operating_cost;
}
// Forward declaration
bool CheckValidity(int vector_size, int* circuit_vector);

// Helper function to traverse the circuit graph
void TraverseCircuit(int current_unit, const std::vector<Unit>& units, 
                    std::unordered_set<int>& reachable_units, 
                    std::unordered_set<int>& reachable_outputs,
                    int num_units) {
    if (current_unit >= num_units) {
        // Reached an output stream
        reachable_outputs.insert(current_unit);
        return;
    }

    if (reachable_units.count(current_unit)) {
        // Already visited this unit
        return;
    }

    reachable_units.insert(current_unit);

    // Traverse concentrate path
    TraverseCircuit(units[current_unit].conc_dest, units, 
                   reachable_units, reachable_outputs, num_units);
    
    // Traverse tailings path
    TraverseCircuit(units[current_unit].tails_dest, units, 
                   reachable_units, reachable_outputs, num_units);
}

bool CheckValidity(int vector_size, int* circuit_vector) {
    int num_units = (vector_size - 1) / 2;
    int feed_dest = circuit_vector[0];

    // 1. Check feed destination is valid (must be a unit, not a product stream)
    if (feed_dest < 0 || feed_dest >= num_units) {
        return false;
    }

    std::vector<Unit> units(num_units);
    for (int i = 0; i < num_units; i++) {
        units[i].conc_dest = circuit_vector[1 + 2*i];
        units[i].tails_dest = circuit_vector[2 + 2*i];

        // 2. Check no self-recycle
        if (units[i].conc_dest == i || units[i].tails_dest == i) {
            return false;
        }

        // 3. Check outputs don't both go to same destination (would be equivalent to a pipe)
        if (units[i].conc_dest == units[i].tails_dest) {
            return false;
        }

        // 4. Check destinations are valid (either units or product streams)
        if (units[i].conc_dest < 0 || units[i].conc_dest > num_units + 2 ||
            units[i].tails_dest < 0 || units[i].tails_dest > num_units + 2) {
            return false;
        }
    }

    // 5. Check all units are accessible from feed
    std::unordered_set<int> reachable_units;
    std::unordered_set<int> reachable_outputs;
    TraverseCircuit(feed_dest, units, reachable_units, reachable_outputs, num_units);

    if (reachable_units.size() != num_units) {
        return false;
    }

    // 6. Check all units can reach at least two different output streams
    // (This is already somewhat covered by the no-pipe rule above)
    if (reachable_outputs.size() < 2) {
        return false;
    }

    return true;
}

double EvaluateCircuitPerformance(int vector_size, int* circuit_vector, 
                                double tolerance, int max_iterations) {
    if (!CheckValidity(vector_size, circuit_vector)) {
        // Return worst possible fitness for invalid circuits
        return waste_penalty_p * 80.0; // Max penalty from all waste
    }

    int num_units = (vector_size - 1) / 2;
    int feed_dest = circuit_vector[0];
    
    std::vector<Unit> units(num_units);
    for (int i = 0; i < num_units; i++) {
        units[i].conc_dest = circuit_vector[1 + 2*i];
        units[i].tails_dest = circuit_vector[2 + 2*i];
    }

    Stream palusznium_product, gormanium_product, tailings_product;

    // Main iteration loop
    for (int iter = 0; iter < max_iterations; iter++) {
        std::vector<Stream> old_feeds(num_units);
        for (int i = 0; i < num_units; i++) {
            old_feeds[i] = units[i].feed;
            units[i].feed = {0, 0, 0}; // Reset feeds
        }

        palusznium_product = {0, 0, 0};
        gormanium_product = {0, 0, 0};
        tailings_product = {0, 0, 0};

        // Set initial feed
        units[feed_dest].feed = {8.0, 12.0, 80.0}; // From specs

        // Process all units
        for (int i = 0; i < num_units; i++) {
            CalculateUnitOutputs(units[i]);

            // Helper function to route streams
            auto routeStream = [&](const Stream& stream, int dest) {
                if (dest == num_units) {
                    palusznium_product.palusznium += stream.palusznium;
                    palusznium_product.gormanium += stream.gormanium;
                    palusznium_product.waste += stream.waste;
                } else if (dest == num_units + 1) {
                    gormanium_product.palusznium += stream.palusznium;
                    gormanium_product.gormanium += stream.gormanium;
                    gormanium_product.waste += stream.waste;
                } else if (dest == num_units + 2) {
                    tailings_product.palusznium += stream.palusznium;
                    tailings_product.gormanium += stream.gormanium;
                    tailings_product.waste += stream.waste;
                } else if (dest >= 0 && dest < num_units) {
                    units[dest].feed.palusznium += stream.palusznium;
                    units[dest].feed.gormanium += stream.gormanium;
                    units[dest].feed.waste += stream.waste;
                }
            };

            routeStream(units[i].concentrate, units[i].conc_dest);
            routeStream(units[i].tailings, units[i].tails_dest);
        }

        // Check convergence
        bool converged = true;
        for (int i = 0; i < num_units; i++) {
            double total_old = old_feeds[i].palusznium + old_feeds[i].gormanium + old_feeds[i].waste;
            double total_new = units[i].feed.palusznium + units[i].feed.gormanium + units[i].feed.waste;
            
            if (total_old > min_flow_rate || total_new > min_flow_rate) {
                double rel_diff = std::abs(total_new - total_old) / std::max(total_old, total_new);
                if (rel_diff > tolerance) {
                    converged = false;
                    break;
                }
            }
        }

        if (converged) {
            break;
        }
    }

    // Calculate economic value
    double palusznium_value = palusznium_product.palusznium * palusznium_price +
                             palusznium_product.gormanium * palusznium_penalty +
                             palusznium_product.waste * waste_penalty_p;
    
    double gormanium_value = gormanium_product.gormanium * gormanium_price +
                            gormanium_product.waste * waste_penalty_g;
    
    // Operating cost (fixed volume case)
    double total_volume = num_units * unit_volume;
    double operating_cost;
    if (total_volume < 150.0) {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0);
    } else {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0) + 
                         1000.0 * std::pow(total_volume - 150.0, 2.0);
    }
    
    // Total fitness is the profit per second
    return palusznium_value + gormanium_value - operating_cost;
}

// Fitness function for the genetic algorithm
double CircuitFitness(int vector_size, int* circuit_vector) {
    const double tolerance = 1e-6;
    const int max_iterations = 1000;
    
    return EvaluateCircuitPerformance(vector_size, circuit_vector, tolerance, max_iterations);
}

// Enhanced circuit evaluation function with variable volume support
double VariableVolumeCircuitFitness(int int_vector_size, int* circuit_vector,
                                   int real_vector_size, double* volume_params) {
    // Check validity first
    if (!CheckValidity(int_vector_size, circuit_vector)) {
        return -24000.0; // Worst possible fitness (all waste at max penalty)
    }

    int num_units = (int_vector_size - 1) / 2;
    
    // Calculate variable volumes using the formula: V_min + (V_max - V_min) * β_i
    const double V_min = 2.5;  // m³
    const double V_max = 20.0; // m³
    std::vector<double> unit_volumes(num_units);
    
    for (int i = 0; i < num_units; i++) {
        // Ensure β_i is in [0, 1] range
        double beta = std::max(0.0, std::min(1.0, volume_params[i]));
        unit_volumes[i] = V_min + (V_max - V_min) * beta;
    }
    
    // Use your existing circuit simulation logic but with variable volumes
    // This is a simplified integration - you'll need to modify your existing
    // circuit evaluation to accept unit volumes as parameters
    
    // For now, use a scaling factor based on average volume relative to fixed case
    double avg_volume = 0.0;
    for (double vol : unit_volumes) {
        avg_volume += vol;
    }
    avg_volume /= num_units;
    
    // Get base fitness with fixed volumes
    double base_fitness = CircuitFitness(int_vector_size, circuit_vector);
    
    // Adjust for variable volumes (this is a simplified approach)
    // In practice, you should integrate the volume calculation directly into your circuit simulator
    double total_volume = avg_volume * num_units;
    double operating_cost;
    
    if (total_volume < 150.0) {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0);
    } else {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0) + 
                         1000.0 * std::pow(total_volume - 150.0, 2.0);
    }
    
    // Subtract the original operating cost (assuming 10 m³ per unit)
    double original_cost = 5.0 * std::pow(num_units * 10.0, 2.0/3.0);
    
    return base_fitness - operating_cost + original_cost;
}

// Validity check for mixed optimization (same as integer-only for this problem)
bool MixedValidityCheck(int int_vector_size, int* circuit_vector,
                       int real_vector_size, double* volume_params) {
    return CheckValidity(int_vector_size, circuit_vector);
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
    
    // Calculate total volume and operating cost
    double total_volume = 0.0;
    for (double vol : volumes) total_volume += vol;
    
    double operating_cost;
    if (total_volume < 150.0) {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0);
    } else {
        operating_cost = 5.0 * std::pow(total_volume, 2.0/3.0) + 
                         1000.0 * std::pow(total_volume - 150.0, 2.0);
    }
    
    std::cout << "\nTotal Volume: " << std::setprecision(1) << total_volume << " m³\n";
    std::cout << "Operating Cost: £" << std::setprecision(2) << operating_cost << "/s\n";
}

int main() {
    std::cout << "=== Mineral Processing Circuit Optimization ===\n";
    std::cout << "Optimizing circuit with 10 processing units\n";
    std::cout << "Feed: 8 kg/s Palusznium, 12 kg/s Gormanium, 80 kg/s Waste\n\n";

    // --- Load config from file ---
    Config config = Config::LoadFromFile("../Config.txt");

    const int num_units = 10;
    const int int_vector_size = 2 * num_units + 1; // 21 integers for 10 units
    const int real_vector_size = num_units;        // 10 volume parameters
    
    // Initialize with a valid starting configuration
    // Feed → Unit 0, simple series configuration with some product outputs
    int* initial_circuit = new int[int_vector_size] {
        0,                    // Feed to Unit 0
        1, num_units + 2,     // Unit 0: Conc → Unit 1, Tails → Tailings
        2, num_units + 2,     // Unit 1: Conc → Unit 2, Tails → Tailings  
        3, num_units + 2,     // Unit 2: Conc → Unit 3, Tails → Tailings
        4, num_units + 2,     // Unit 3: Conc → Unit 4, Tails → Tailings
        5, num_units + 2,     // Unit 4: Conc → Unit 5, Tails → Tailings
        6, num_units + 2,     // Unit 5: Conc → Unit 6, Tails → Tailings
        7, num_units + 2,     // Unit 6: Conc → Unit 7, Tails → Tailings
        8, num_units + 2,     // Unit 7: Conc → Unit 8, Tails → Tailings
        9, num_units + 2,     // Unit 8: Conc → Unit 9, Tails → Tailings
        num_units, num_units + 1  // Unit 9: Conc → Palusznium, Tails → Gormanium
    };
    
    // Initialize with mid-range volumes (β = 0.5 → V = 11.25 m³ each)
    double* initial_volumes = new double[real_vector_size] {0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5, 0.5};
    
    // First, test the fixed volume optimization (integer only)
    std::cout << ">>> Running Fixed Volume Circuit Optimization\n";
    GeneticAlgorithm::AlgorithmParameters fixed_params;
    fixed_params.population_size = 100;
    fixed_params.max_iterations = 500;
    fixed_params.mutation_rate = 0.05;  // Lower mutation rate for more stable convergence
    fixed_params.crossover_rate = 0.85;
    fixed_params.verbose = true;
    // fixed_params.convergence_threshold = 1e-6;
    // fixed_params.convergence_generations = 10;
    
    // Set integer bounds: circuit connections can go to units (0 to num_units-1) 
    // or to products (num_units to num_units+2)
    for (int i = 0; i < int_vector_size; ++i) {
        if (i == 0) {
            // Feed destination: only to units (0 to num_units-1)
            fixed_params.int_bounds.emplace_back(0, num_units - 1);
        } else {
            // Unit outputs: to units or products (0 to num_units+2)
            fixed_params.int_bounds.emplace_back(0, num_units + 2);
        }
    }
    
    GeneticAlgorithm fixed_ga(int_vector_size, initial_circuit, CircuitFitness, 
                             CheckValidity, fixed_params);
    
    int result = fixed_ga.optimize();
    if (result == 0) {
        std::cout << "✅ Fixed Volume Optimization Success!\n";
        auto best_circuit = fixed_ga.getBestIntSolution();
        double best_fitness = fixed_ga.getBestFitness();
        
        // Create fixed volumes for analysis
        std::vector<double> fixed_volumes(num_units, 10.0);
        PrintCircuitAnalysis(best_circuit, fixed_volumes, best_fitness, num_units);
        
        // Copy best solution for variable volume optimization
        std::memcpy(initial_circuit, best_circuit.data(), int_vector_size * sizeof(int));
    } else {
        std::cerr << "❌ Fixed Volume Optimization Failed.\n";
    }
    
    // Now run the variable volume optimization (mixed integer/real)
    std::cout << "\n>>> Running Variable Volume Circuit Optimization\n";
    GeneticAlgorithm::AlgorithmParameters variable_params;
    variable_params.population_size = config.population_size;
    variable_params.max_iterations = config.GA_max_iterations;
    variable_params.mutation_rate = config.mutation_rate;
    variable_params.crossover_rate = config.crossover_rate;
    variable_params.verbose = true; // Set manually or add to config if desired
    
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
        std::cerr << "❌ Variable Volume Optimization Failed.\n";
    }
    
    // Analyze convergence and performance
    std::cout << "\n=== Performance Analysis ===\n";
    if (result == 0) {
        std::cout << "Algorithm converged successfully\n";
        std::cout << "Final population diversity and convergence metrics available in GA object\n";
    }
    
    // Cleanup
    delete[] initial_circuit;
    delete[] initial_volumes;
    
    std::cout << "\n=== Optimization Complete ===\n";
    return 0;
    std::cout << "Read file.\n";
}