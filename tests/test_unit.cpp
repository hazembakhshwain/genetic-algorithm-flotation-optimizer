#include "../include/CUnit.h"
#include <iostream>
#include <cassert>
#include <cmath>

void test_compute_output_streams() {
    CUnit unit;

    // Input: Palusznium, Gormanium, Waste
    unit.input_stream = {10.0, 5.0, 100.0};
    unit.volume = 10.0;

    std::array<double, MATERIAL_COUNT> rate_constants = {0.008, 0.004, 0.0005};

    unit.compute_output_streams(rate_constants);

    // Check flow is conserved per material
    for (int i = 0; i < MATERIAL_COUNT; ++i) {
        double input = unit.input_stream[i];
        double output = unit.conc_stream[i] + unit.tails_stream[i];
        assert(std::abs(output - input) < 1e-6);
    }

    std::cout << "✅ test_compute_output_streams passed.\n";
}

int main() {
    test_compute_output_streams();
    return 0;
}