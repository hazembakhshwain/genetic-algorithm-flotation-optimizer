#pragma once
#include <array>
#include <string>
#include "CUnit.h"  // MATERIAL_COUNT already defined here
#include <vector>

// constexpr int MATERIAL_COUNT = 3;

struct Config {
    int max_iterations;
    double tolerance;

    std::array<double, MATERIAL_COUNT> feed_stream;
    std::array<double, MATERIAL_COUNT> rate_constants;
    std::array<std::array<double, MATERIAL_COUNT>, 3> reward_matrix;

    double penalty_non_converge;
    double penalty_flow_mismatch;


    // GA parameters
    int GA_max_iterations;
    int population_size;
    double mutation_rate;
    double crossover_rate;

    std::vector<std::pair<int, int>> int_bounds;        // (min, max) for each int gene
    std::vector<std::pair<double, double>> real_bounds; // (min, max) for each real gene
    
    static Config LoadFromFile(const std::string& path);

};