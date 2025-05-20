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

void test_simulation_complex_5_units() {
    // Circuit with 5 units and complex connections
    int circuit_vector[] = {
        0,  // feed → unit 0
        1, 2,  // unit 0: conc → unit 1, tail → unit 2
        3, 4,  // unit 1: conc → unit 3, tail → unit 4
        5, 6,  // unit 2: conc → P_stream, tail → G_stream
        6, 7,  // unit 3: conc → G_stream, tail → T_stream
        7, 8   // unit 4: conc → T_stream, tail → T_stream
    };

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

    int circuit_vector[] = {
        0,   // feed → unit 0
        1, 2,    // unit 0: conc → 1, tail → 2
        3, 4,    // unit 1: conc → 3, tail → 4
        5, 6,    // unit 2: conc → 5, tail → 6
        7, 8,    // unit 3: conc → 7, tail → 8
        9, 6,    // unit 4: conc → 9, tail → 6 (backflow)
        8, 9,    // unit 5: conc → 8, tail → 9
        10, 11,  // unit 6: conc → Gormanium, tail → Tailings
        0, 4,    // unit 7: conc → unit 0 (backflow), tail → 4
        10, 12,   // unit 8: conc → Gormanium, tail → Tailings
        12, 12   // unit 9: conc → Tailings, tail → Tailings
    };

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
    int circuit_vector[] = {
        0, 3, 1,  // unit 0: conc → unit 3, tail → unit 1
        3, 2,     // unit 1: conc → unit 3, tail → unit 2
        3, 5,     // unit 2: conc → unit 3, tail → unit 5
        4, 7,     // unit 3: conc → unit 4, tail → Gormanium stream
        6, 3,     // unit 4: conc → Palusznium stream, tail → unit 3
        8, 8      // unit 5: conc → Tailings stream, tail → Tailings stream
    };

    Simulator_Parameters params = {1e-6, 10000};

    double score = circuit_performance(13, circuit_vector, params);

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
    // test_simulation_basic();
    // test_simulation_predictable_single_unit();
    // test_simulation_complex_5_units();
    // test_simulation_complex_10_units();
    test_simulation_from_figure_3();
    return 0;
}