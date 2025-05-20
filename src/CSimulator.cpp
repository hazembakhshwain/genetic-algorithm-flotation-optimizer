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

struct Simulator_Parameters default_simulator_parameters = {1e-6, 10000};

// fake answer vector for testing
int fake_answer_vector[] = {0, 1, 2, 2, 3, 4, 2, 1, 4, 4, 5, 4, 4, 1, 2, 6};

// This function evaluates the performance of a circuit
double circuit_performance(int vector_size, int* circuit_vector,
                           int unit_parameters_size, double* unit_parameters,
                           struct Simulator_Parameters simulator_parameters) {
    Circuit circuit(vector_size, circuit_vector, unit_parameters_size, unit_parameters);
    int num_units = (vector_size - 1) / 2;

    static Config config = Config::LoadFromFile("../Config.txt");
    std::array<double, MATERIAL_COUNT> rate_constants = config.rate_constants;
    std::array<std::array<double, MATERIAL_COUNT>, 3> reward_matrix = config.reward_matrix;

    std::array<std::array<double, MATERIAL_COUNT>, 3> outlet_streams = {};

    std::vector<std::array<double, MATERIAL_COUNT>> last_input_streams(num_units, std::array<double, MATERIAL_COUNT>{});

    bool converged = false;

    // initialize all unit input streams with the feed
    for (auto& unit : circuit.units) {
        unit.input_stream = config.feed_stream;
    }

    for (int iter = 0; iter < simulator_parameters.max_iterations; ++iter) {
        // store previous iteration's input streams
        for (int i = 0; i < num_units; ++i) {
            last_input_streams[i] = circuit.units[i].input_stream;
        }

        std::vector<std::array<double, MATERIAL_COUNT>> new_input_streams(num_units, std::array<double, MATERIAL_COUNT>{});
        std::array<std::array<double, MATERIAL_COUNT>, 3> new_outlet_streams = {};

        // distribute the feed to the first unit
        int feed_unit = circuit_vector[0];
        if (feed_unit >= 0 && feed_unit < num_units) {
            for (int m = 0; m < MATERIAL_COUNT; ++m) {
                new_input_streams[feed_unit][m] += config.feed_stream[m];
            }
        }

        // loop through units
        for (int i = 0; i < num_units; ++i) {
            circuit.units[i].input_stream = last_input_streams[i];
            CUnit& unit = circuit.units[i];
            unit.compute_output_streams(rate_constants);

            // update connections
            if (unit.conc_num < num_units) {
                for (int m = 0; m < MATERIAL_COUNT; ++m) {
                    new_input_streams[unit.conc_num][m] += unit.conc_stream[m];
                }
            } else if (unit.conc_num <= num_units + 2) {
                int outlet = unit.conc_num - num_units;
                for (int m = 0; m < MATERIAL_COUNT; ++m) {
                    new_outlet_streams[outlet][m] += unit.conc_stream[m];
                }
            }

            if (unit.tails_num < num_units) {
                for (int m = 0; m < MATERIAL_COUNT; ++m) {
                    new_input_streams[unit.tails_num][m] += unit.tails_stream[m];
                }
            } else if (unit.tails_num <= num_units + 2) {
                int outlet = unit.tails_num - num_units;
                for (int m = 0; m < MATERIAL_COUNT; ++m) {
                    new_outlet_streams[outlet][m] += unit.tails_stream[m];
                }
            }
        }

        double max_unit_feed_change = 0.0;
        for (int i = 0; i < num_units; ++i) {
            for (int m = 0; m < MATERIAL_COUNT; ++m) {
                max_unit_feed_change = std::max(max_unit_feed_change,
                    std::abs(new_input_streams[i][m] - last_input_streams[i][m]));
            }
        }

        outlet_streams = new_outlet_streams;

        if (max_unit_feed_change < simulator_parameters.tolerance) {
            converged = true;
            break;
        }

        for (int i = 0; i < num_units; ++i) {
            circuit.units[i].input_stream = new_input_streams[i];
        }
    }

    if (!converged) {
        return config.penalty_non_converge;
    }

    // calculate reward
    double score = 0.0;
    for (int s = 0; s < 3; ++s) {
        for (int m = 0; m < MATERIAL_COUNT; ++m) {
            score += reward_matrix[s][m] * outlet_streams[s][m];
        }
    }

    // calculate total volume
    double total_volume = 0.0;
    for (const auto& unit : circuit.units) {
        total_volume += unit.volume;
    }

    // calculate operating cost
    double operating_cost = 0.0;
    if (total_volume >= 150.0) {
        operating_cost = 5 * std::pow(total_volume, 2.0 / 3.0) +
                         1000 * std::pow(total_volume - 150.0, 2.0);
    } else {
        operating_cost = 5 * std::pow(total_volume, 2.0 / 3.0);
    }

    // subtract cost
    score -= operating_cost;

    return score;
}

// wrapper for default Simulator_Parameters
double circuit_performance(int vector_size, int* circuit_vector,
                           int unit_parameters_size, double* unit_parameters) {
    return circuit_performance(vector_size, circuit_vector,
                               unit_parameters_size, unit_parameters,
                               default_simulator_parameters);
}

// overloaded function assuming default unit parameters of 1.0
double circuit_performance(int vector_size, int* circuit_vector) {
    int num_parameters = (vector_size - 1) / 2;
    double* parameters = new double[num_parameters];
    for (int i = 0; i < num_parameters; ++i) {
        parameters[i] = 1.0;
    }

    double result = circuit_performance(vector_size, circuit_vector,
                                        num_parameters, parameters,
                                        default_simulator_parameters);

    delete[] parameters;
    return result;
}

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