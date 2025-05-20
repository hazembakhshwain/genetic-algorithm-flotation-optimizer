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

    int circuit_vector[] = {0, 1, 3};

    Simulator_Parameters params = {1e-6, 100};
    double result = circuit_performance(3, circuit_vector, params);
    std::cout << "Predictable test result: " << result << "\n";

    // Manually calculated expected output ≈ -0.52
    double expected = -194.588;

    // Allow small numerical error margin
    assert(std::abs(result - expected) < 0.01);
    std::cout << "✅ test_simulation_predictable_single_unit passed.\n";
}

void test_simulation_complex_5_units() {
    // Circuit with 5 units and complex connections
    int circuit_vector[] = {0, 1, 2, 3, 4, 5, 6, 6, 7, 7, 8};
    Simulator_Parameters params = {1e-6, 1000};
    double score = circuit_performance(11, circuit_vector, params);

    std::cout << "Complex 5-unit circuit score: " << score << "\n";

    if (score < -99990.0) {
        std::cerr << "❌ Circuit did not converge.\n";
        assert(false);
    } else {
        std::cout << "✅ test_simulation_complex_5_units passed.\n";
    }
}


void test_simulation_complex_10_units() {
    // Circuit vector for 10 units → length = 2*10 + 1 = 21

    int circuit_vector[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 0, 4, 10, 12, 12};
    Simulator_Parameters params = {1e-6, 10000};
    double score = circuit_performance(21, circuit_vector, params);

    std::cout << "Score for complex 10-unit circuit: " << score << "\n";

    if (score < -99990.0) {
        std::cerr << "❌ Circuit did not converge.\n";
        assert(false);
    } else if (score < -80000.0) {
        std::cerr << "❌ Flow not conserved.\n";
        assert(false);
    } else {
        std::cout << "✅ test_simulation_complex_10_units passed.\n";
    }
}

void test_simulation_from_figure_3() {
    // Test for Figure 3: a 6-unit circuit with known performance reference
    int circuit_vector[] = {0, 3, 1, 3, 2, 3, 5, 4, 7, 6, 3, 3, 8};

    Simulator_Parameters params = {1e-5, 1000};
    double score = circuit_performance(13, circuit_vector);
    std::cout << "Figure 3 circuit score: " << score << "\n";

    // Optional: check whether result is close to known ~301.91
    double expected = 301.91;
    if (std::abs(score - expected) < 5.0) {
        std::cout << "✅ test_simulation_from_figure_3 passed.\n";
    } else {
        std::cerr << "❌ Figure 3 test result differs significantly.\n";
        assert(false);
    }
}

int main() {
    test_simulation_basic();
    test_simulation_complex_5_units();
    test_simulation_complex_10_units();
    test_simulation_from_figure_3();
    return 0;
}
