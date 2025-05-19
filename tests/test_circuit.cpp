#include "../include/CCircuit.h"
#include <iostream>
#include <cassert>

void test_circuit_from_vector() {
    // Create a dummy vector for 3 units (length = 2*3 + 1 = 7)
    // Each pair: conc_num, tails_num
    // Final element = feed destination
    int circuit_vector[] = {
        0,      // Feed goes to unit 0
        1, 2,   // Unit 0
        2, 3,   // Unit 1
        3, 4,   // Unit 2
    };

    Circuit circuit(7, circuit_vector);

    // Check that routing was set correctly
    assert(circuit.units[0].conc_num == 1);
    assert(circuit.units[0].tails_num == 2);
    assert(circuit.units[1].conc_num == 2);
    assert(circuit.units[1].tails_num == 3);
    assert(circuit.units[2].conc_num == 3);
    assert(circuit.units[2].tails_num == 4);

    // Check feed was applied to unit 0
    assert(circuit.units[0].input_stream[0] == 8.0);  // Palusznium
    assert(circuit.units[0].input_stream[1] == 12.0); // Gormanium
    assert(circuit.units[0].input_stream[2] == 80.0); // Waste

    std::cout << "✅ test_circuit_from_vector passed.\n";
}

int main() {
    test_circuit_from_vector();
    return 0;
}