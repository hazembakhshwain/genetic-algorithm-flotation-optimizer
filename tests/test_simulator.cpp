#include "../include/CSimulator.h"
#include <iostream>
#include <cassert>
#include <cmath>

void test_simulation_basic() {
    int circuit_vector[] = {
        0,  // Feed → Unit 0
        1, 3,  // Unit 0 → conc: Unit 1, tails: Gormanium
        2, 4   // Unit 1 → conc: Palusznium, tails: Tailings
    };

    Simulator_Parameters params = {0.001, 100};

    double result = circuit_performance(5, circuit_vector, params);

    std::cout << "Sim result: " << result << "\n";

    if (result == -99999.0) {
        std::cerr << "❌ Did not converge.\n";
        assert(false);
    } else if (result == -88888.0) {
        std::cerr << "❌ Flow not conserved.\n";
        assert(false);
    } else {
        std::cout << "✅ test_simulation_basic passed.\n";
    }
}

void test_simulation_predictable_single_unit() {
    // Circuit:
    // Feed → Unit 0
    // Unit 0 conc → Palusznium stream (index 1)
    // Unit 0 tails → Tailings stream (index 3)

    // With 1 unit, outlets start at index 1:
    // Palusznium = 1, Gormanium = 2, Tailings = 3

    int circuit_vector[] = {
        0,  // feed → unit 0
        1, 3  // unit 0: conc → Palusznium, tails → Tailings
    };

    Simulator_Parameters params = {1e-6, 100};

    double result = circuit_performance(3, circuit_vector, params);

    std::cout << "Predictable test result: " << result << "\n";

    // Manually calculated expected output ≈ -0.52
    double expected = -0.52;

    // Allow small numerical error margin
    assert(std::abs(result - expected) < 0.01);
    std::cout << "✅ test_simulation_predictable_single_unit passed.\n";
}

int main() {
    test_simulation_basic();
    test_simulation_predictable_single_unit();
    return 0;
}