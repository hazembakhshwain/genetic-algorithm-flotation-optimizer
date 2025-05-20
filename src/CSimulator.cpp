#include "CUnit.h"
#include "CCircuit.h"
#include "CSimulator.h"

#include <cmath>

struct Simulator_Parameters default_simulator_parameters = {1e-6, 10000};

int fake_answer_vector[] = {0, 1, 2, 2, 3, 4, 2, 1, 4, 4, 5, 4, 4, 1, 2, 6};
#include "CUnit.h"
#include "CCircuit.h"
#include "CSimulator.h"

#include <array>
#include <cmath>
#include <vector>
#include <iostream>

#include "Config.h"
#include <fstream>
#include <sstream>
#include <iostream>


double circuit_performance(int vector_size, int* circuit_vector,
                           int unit_parameters_size, double* unit_parameters,
                           struct Simulator_Parameters simulator_parameters) {
    
    // === Step 1: Build the circuit ===
    Circuit circuit(vector_size, circuit_vector, unit_parameters_size, unit_parameters);
    int num_units = (vector_size - 1) / 2;

    // === Step 2: Load config from file (only once per run) ===
    static Config config = Config::LoadFromFile("../Config.txt");
    // std::cout << "[Debug] Loaded FEED_PAL = " << config.feed_stream[0] << std::endl;
    std::array<double, MATERIAL_COUNT> rate_constants = config.rate_constants;
    std::array<std::array<double, MATERIAL_COUNT>, 3> reward_matrix = config.reward_matrix;

    // === Step 3: Iterative flow solver ===
    std::array<std::array<double, MATERIAL_COUNT>, 3> outlet_streams = {};

    bool converged = false;
    for (int iter = 0; iter < simulator_parameters.max_iterations; ++iter) {
        //
        if (iter == 0) {
            for (auto& unit : circuit.units) {
                unit.input_stream = {8, 12, 80}; // Initial guess
            }
        }
        else
        {
            for (auto& unit : circuit.units) {
                unit.input_stream.fill(0.0);
            }
        }
        // Re-apply feed
        int feed_unit = circuit_vector[0];
        if (feed_unit >= 0 && feed_unit < num_units) {
            circuit.units[feed_unit].input_stream = config.feed_stream;
        }

        // check to which unit the feed is going
        std::cout << "[Debug] Feed unit: " << feed_unit << std::endl;
        std::cout << "iteration: " << iter << std::endl;
        std::cout << "\n" << std::endl;

        // Reset outlet streams
        std::array<std::array<double, MATERIAL_COUNT>, 3> new_outlet_streams = {};

        for (int i = 0; i < num_units; ++i) {
            CUnit& unit = circuit.units[i];
            unit.compute_output_streams(rate_constants);

            // Route concentrate
            if (unit.conc_num < num_units) {
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    circuit.units[unit.conc_num].input_stream[m] += unit.conc_stream[m];
            } else if (unit.conc_num <= num_units + 2) {
                int outlet = unit.conc_num - num_units;
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    new_outlet_streams[outlet][m] += unit.conc_stream[m];
            }

            // Route tailings
            if (unit.tails_num < num_units) {
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    circuit.units[unit.tails_num].input_stream[m] += unit.tails_stream[m];
            } else if (unit.tails_num <= num_units + 2) {
                int outlet = unit.tails_num - num_units;
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    new_outlet_streams[outlet][m] += unit.tails_stream[m];
            }
            std::cout << "[Debug] Unit " << i << " conc_num: " << unit.conc_num
                      << ", tails_num: " << unit.tails_num << std::endl;
            // output this vector: {0,3,1,3,2,3,5,4,7,6,3,3,8};
            std::cout << "input vector: {0, 0:3,1, 1:3,2, 2:3,5, 3:4,7, 4:6,3, 5:3,8}" << std::endl;
            std::cout << "\n" << std::endl;
        }

        // Convergence check
        double max_change = 0.0;
        for (int i = 0; i < 3; ++i) {
            for (int m = 0; m < MATERIAL_COUNT; ++m) {
                double delta = std::abs(new_outlet_streams[i][m] - outlet_streams[i][m]);
                if (delta > max_change) max_change = delta;
            }
        }

        outlet_streams = new_outlet_streams;
        std::cout << "[Debug] Max change: " << max_change << "\n";

        if (max_change < simulator_parameters.tolerance) {
            converged = true;
            break;
        }
    }

    // === Step 4: Error checks ===
    if (!converged) {
        return config.penalty_non_converge;
    }

    // // Flow conservation check: input = output
    // double total_in = config.feed_stream[0] + config.feed_stream[1] + config.feed_stream[2];
    // double total_out = 0.0;

    // for (int s = 0; s < 3; ++s)
    //     for (int m = 0; m < MATERIAL_COUNT; ++m)
    //         total_out += outlet_streams[s][m];

    // if (std::abs(total_in - total_out) > 1e-1) {
    //     std::cerr << "[Warning] Flow not conserved. In = " << total_in
    //               << ", Out = " << total_out << " " << std::abs(total_in - total_out) << "\n";
    //     return config.penalty_flow_mismatch;
    // }

    // === Step 5: Score fitness ===
    double score = 0.0;
    for (int stream = 0; stream < 3; ++stream) {
        for (int m = 0; m < MATERIAL_COUNT; ++m) {
            score += reward_matrix[stream][m] * outlet_streams[stream][m];
        }
    }

    // === Step 6: Print outlet stream breakdown with grades ===
    std::array<std::string, 3> stream_names = {"Palusznium Stream", "Gormanium Stream", "Tailings Stream"};
    std::array<std::string, 3> material_names = {"Palusznium", "Gormanium", "Waste"};
    
    std::cout << "\n[Outlet stream breakdown]:\n";
    for (int s = 0; s < 3; ++s) {
      double stream_total = 0.0;
      for (int m = 0; m < MATERIAL_COUNT; ++m) {
        stream_total += outlet_streams[s][m];
      }
      
      std::cout << stream_names[s] << " (total: " << stream_total << " kg/s)\n";
      for (int m = 0; m < MATERIAL_COUNT; ++m) {
        double mass = outlet_streams[s][m];
        double grade = (stream_total > 0.0) ? (mass / stream_total * 100.0) : 0.0;
        std::cout << "  " << material_names[m] << ": "
                  << mass << " kg/s (grade: " << grade << "%)\n";
      }
    }
    
    // === Step 7: Recovery rates ===
    double feed_pal = config.feed_stream[0];
    double feed_gor = config.feed_stream[1];

    double pal_recovery = (feed_pal > 0.0) ? outlet_streams[0][0] / feed_pal * 100.0 : 0.0;
    double gor_recovery = (feed_gor > 0.0) ? outlet_streams[1][1] / feed_gor * 100.0 : 0.0;

    std::cout << "\n[Recovery rates]:\n";
    std::cout << "  Palusznium recovery to Pal stream: " << pal_recovery << "%\n";
    std::cout << "  Gormanium recovery to Gormanium stream: " << gor_recovery << "%\n";

    return score;
}

// overloads (delete if not needed)
double circuit_performance(int vector_size, int* circuit_vector,
                        int unit_parameters_size, double *unit_parameters){
  return circuit_performance(vector_size, circuit_vector,
                          unit_parameters_size, unit_parameters,
                          default_simulator_parameters);
};
double circuit_performance(int vector_size, int* circuit_vector){
    int num_parameters = (vector_size-1)/2;
    double *parameters;
    parameters = new double[num_parameters];
    for (int i=0; i<num_parameters; i++) {
        parameters[i] = 1.0;
    }
    return circuit_performance(vector_size, circuit_vector, 
                            num_parameters, parameters,
                            default_simulator_parameters);
};

double circuit_performance(int vector_size, int* circuit_vector,
                           struct Simulator_Parameters simulator_parameters) {
    int num_params = (vector_size - 1) / 2;
    double* default_params = new double[num_params];
    for (int i = 0; i < num_params; ++i) {
        default_params[i] = 1.0;
    }

    double result = circuit_performance(vector_size, circuit_vector, num_params, default_params, simulator_parameters);
    delete[] default_params;
    return result;
}
// Other functions and variables to evaluate a real circuit.