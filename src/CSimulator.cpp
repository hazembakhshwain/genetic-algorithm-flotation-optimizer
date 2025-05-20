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

    // === Step 2: Load config ===
    static Config config = Config::LoadFromFile("../Config.txt");
    std::array<double, MATERIAL_COUNT> rate_constants = config.rate_constants;
    std::array<std::array<double, MATERIAL_COUNT>, 3> reward_matrix = config.reward_matrix;

    // === Step 3: Iterative solver ===
    std::array<std::array<double, MATERIAL_COUNT>, 3> outlet_streams = {};
    std::vector<std::array<double, MATERIAL_COUNT>> last_input_streams(num_units, std::array<double, MATERIAL_COUNT>{});
    bool converged = false;

    std::cout << "[Debug] Feed unit: " << circuit_vector[0] << "\n";

    // Initial guess: every unit starts with feed
    for (auto& unit : circuit.units)
        unit.input_stream = config.feed_stream;

    for (int iter = 0; iter < simulator_parameters.max_iterations; ++iter) {
        // Step 2: Save previous input streams
        for (int i = 0; i < num_units; ++i)
            last_input_streams[i] = circuit.units[i].input_stream;

        // Step 3: Prepare new input streams
        std::vector<std::array<double, MATERIAL_COUNT>> new_input_streams(num_units, std::array<double, MATERIAL_COUNT>{});
        std::array<std::array<double, MATERIAL_COUNT>, 3> new_outlet_streams = {};

        // Step 4: Reinject external feed into feed unit
        int feed_unit = circuit_vector[0];
        if (feed_unit >= 0 && feed_unit < num_units) {
            for (int m = 0; m < MATERIAL_COUNT; ++m)
                new_input_streams[feed_unit][m] += config.feed_stream[m];
        }

        // Step 5: Compute outputs and accumulate routes
        for (int i = 0; i < num_units; ++i) {
            circuit.units[i].input_stream = last_input_streams[i];
            CUnit& unit = circuit.units[i];
            unit.compute_output_streams(rate_constants);

            if (iter == 0) {
                std::cout << "\n[Debug] Iteration: " << iter << " | Unit " << i << "\n";
                std::cout << "  Input: ";
                for (double val : unit.input_stream) std::cout << val << " ";
                std::cout << "\n  Output Conc: ";
                for (double val : unit.conc_stream) std::cout << val << " ";
                std::cout << "\n  Output Tails: ";
                for (double val : unit.tails_stream) std::cout << val << " ";
                std::cout << "\n  Routing Conc to: " << unit.conc_num << ", Tails to: " << unit.tails_num << "\n";
            }

            // Route concentrate
            if (unit.conc_num < num_units) {
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    new_input_streams[unit.conc_num][m] += unit.conc_stream[m];
            } else if (unit.conc_num <= num_units + 2) {
                int outlet = unit.conc_num - num_units;
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    new_outlet_streams[outlet][m] += unit.conc_stream[m];
            }

            // Route tailings
            if (unit.tails_num < num_units) {
                for (int m = 0; m < MATERIAL_COUNT; ++m)
                    new_input_streams[unit.tails_num][m] += unit.tails_stream[m];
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

        // Step 6: Convergence check
        double max_unit_feed_change = 0.0;
        for (int i = 0; i < num_units; ++i)
            for (int m = 0; m < MATERIAL_COUNT; ++m)
                max_unit_feed_change = std::max(max_unit_feed_change,
                    std::abs(new_input_streams[i][m] - last_input_streams[i][m]));

        outlet_streams = new_outlet_streams;
        std::cout << "[Debug] Max change: " << max_unit_feed_change << "\n";

        if (max_unit_feed_change < simulator_parameters.tolerance) {
            converged = true;
            std::cout << "\n[Debug] Converged after " << iter + 1 << " iterations (Δ = "
                      << max_unit_feed_change << ", tolerance = " << simulator_parameters.tolerance << ")\n";
            break;
        }

        // Step 7: Update streams for next round
        for (int i = 0; i < num_units; ++i)
            circuit.units[i].input_stream = new_input_streams[i];
    }

    if (!converged) {
        std::cerr << "[Error] Did not converge after " << simulator_parameters.max_iterations << " iterations.\n";
        return config.penalty_non_converge;
    }

    // === Step 8: Score ===
    double score = 0.0;
    for (int s = 0; s < 3; ++s)
        for (int m = 0; m < MATERIAL_COUNT; ++m)
            score += reward_matrix[s][m] * outlet_streams[s][m];

    // === Step 8.5: Apply volume penalty if applicable ===
    double total_volume = 0.0;
    for (const auto& unit : circuit.units)
        total_volume += unit.volume;

    double operating_cost = 0.0;
    if (total_volume >= 150.0) {
        operating_cost = 5 * std::pow(total_volume, 2.0 / 3.0) +
                        1000 * std::pow(total_volume - 150.0, 2.0);
    } else {
        operating_cost = 5 * std::pow(total_volume, 2.0 / 3.0);
    }

    score -= operating_cost;

    std::cout << "\n[Operating Cost Penalty]:\n";
    std::cout << "  Total volume: " << total_volume << " m^3\n";
    std::cout << "  Penalty: " << operating_cost << "\n";
    std::cout << "  Adjusted Score: " << score << "\n";

    // === Step 9: Recovery ===
    double pal_recovery = config.feed_stream[0] > 0 ? outlet_streams[0][0] / config.feed_stream[0] * 100.0 : 0.0;
    double gor_recovery = config.feed_stream[1] > 0 ? outlet_streams[1][1] / config.feed_stream[1] * 100.0 : 0.0;

    // === Step 10: Output ===
    std::array<std::string, 3> stream_names = {"Palusznium Stream", "Gormanium Stream", "Tailings Stream"};
    std::array<std::string, 3> material_names = {"Palusznium", "Gormanium", "Waste"};

    std::cout << "\n[Outlet stream breakdown]:\n";
    for (int s = 0; s < 3; ++s) {
        double stream_total = 0.0;
        for (int m = 0; m < MATERIAL_COUNT; ++m)
            stream_total += outlet_streams[s][m];

        std::cout << stream_names[s] << " (total: " << stream_total << " kg/s)\n";
        for (int m = 0; m < MATERIAL_COUNT; ++m) {
            double mass = outlet_streams[s][m];
            double grade = (stream_total > 0.0) ? (mass / stream_total * 100.0) : 0.0;
            std::cout << "  " << material_names[m] << ": " << mass << " kg/s (grade: " << grade << "%)\n";
        }
    }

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