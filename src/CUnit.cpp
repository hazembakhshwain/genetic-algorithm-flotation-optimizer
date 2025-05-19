#include "CUnit.h"
#include <cmath>

void CUnit::compute_output_streams(const std::array<double, MATERIAL_COUNT>& rate_constants) {
    double total_input = 0.0;
    for (double mass : input_stream)
        total_input += mass;

    if (total_input == 0.0) {
        conc_stream.fill(0.0);
        tails_stream.fill(0.0);
        return;
    }

    double residence_time = volume / total_input;  // τ = V / Q

    for (int i = 0; i < MATERIAL_COUNT; ++i) {
        double R = 1.0 - std::exp(-rate_constants[i] * residence_time);
        conc_stream[i] = input_stream[i] * R;
        tails_stream[i] = input_stream[i] * (1.0 - R);
    }
}