#include "CUnit.h"
#include <cmath>
#include <iostream>
 
void CUnit::compute_output_streams(const std::array<double, MATERIAL_COUNT>& rate_constants) {
    double total_input = 0.0;
    for (double mass : input_stream)
        total_input += mass;
    std::cout << "Total input: " << total_input << std::endl;
    std::cout << "Input stream: ";
    for (double mass : input_stream)
        std::cout << mass << " ";
    std::cout << std::endl;
    
 
    if (total_input <= 1e-12) {
        conc_stream.fill(0.0);
        tails_stream.fill(0.0);
        return;
    }
 
    const double phi = 0.1;
    const double rho = 3000.0;
    double flow_volume = total_input / rho;
    if (flow_volume < 1e-10) flow_volume = 1e-10;
 
    double residence_time = (phi * volume) / flow_volume;
 
    for (int i = 0; i < MATERIAL_COUNT; ++i) {
        double k = rate_constants[i];
        double k_tau = k * residence_time;
        double R = k_tau / (1.0 + k_tau);
        conc_stream[i] = input_stream[i] * R;
        tails_stream[i] = input_stream[i] * (1.0 - R);
    }
}
