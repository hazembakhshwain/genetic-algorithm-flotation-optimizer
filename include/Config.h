#pragma once
#include <array>
#include <string>
#include "CUnit.h"  // MATERIAL_COUNT already defined here


// constexpr int MATERIAL_COUNT = 3;

struct Config {
    int max_iterations;
    double tolerance;

    std::array<double, MATERIAL_COUNT> feed_stream;
    std::array<double, MATERIAL_COUNT> rate_constants;
    std::array<std::array<double, MATERIAL_COUNT>, 3> reward_matrix;

    double penalty_non_converge;
    double penalty_flow_mismatch;

    static Config LoadFromFile(const std::string& path);
};