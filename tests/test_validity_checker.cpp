#include <iostream>

#include "CUnit.h"
#include "CCircuit.h"

int main(int argc, char * argv[]){
    Circuit circuit1(1); // N=1
    Circuit circuit2(2); // N=2
    Circuit circuit3(3); // N=3
    Circuit circuit4(4); // N=4
    Circuit circuit5(5); // N=5

    auto run_test = [&](Circuit &c, int *vec, int sz, bool expect, const char *desc){
        bool ok = c.check_validity(sz, vec);
        std::cout << desc << ": ";
        if (ok == expect) {
            std::cout << "pass\n";
        } else {
            std::cout << "FAIL\n";
            exit(1);
        }
    };

    // 1. Minimum length and parity check: Invalid when vector_size < 3 or an even length
    int too_short[]     = {0};        // sz=1 <3
    int even_length[]   = {0,1,2,3};  // sz=4 even
    run_test(circuit1, too_short,   1,    false, "Too short vector");
    run_test(circuit1, even_length, 4,    false, "Even-length vector");

    // 2. Feed index range check: Invalid when the value is negative or >= N
    int feed_neg[] = {-1, 0, 1};     // feed_idx=-1
    int feed_oor[] = {1, 0, 2};      // feed_idx=1 >= N=1
    run_test(circuit1, feed_neg, 3,   false, "Feed index negative");
    run_test(circuit1, feed_oor, 3,   false, "Feed index out of range");

    // 3. Pointer range check: conc/tails is invalid when it is not [0, N 3)
    // For N=1, [0,4) is valid; here,4 is used for the out-of-bounds test
    int out_of_range[] = {0, 0, 4};
    run_test(circuit1, out_of_range, 3, false, "Conc/Tails index out of range");

    // 4. Self-loop check: Invalid when the output of any unit points to itself
    // N=2, units[0] conc=0(self), tails=1
    int self_loop[] = {0, 0, 1, 1, 2};
    run_test(circuit2, self_loop, 5,  false, "Self-loop detected");

    // 5. Double-pointing to the same unit check: invalid when conc == tails
    // N=2, units[0] conc=1, tails=1
    int dual_target[] = {0, 1,1, 0,2};
    run_test(circuit2, dual_target, 5, false, "Dual-target same unit");

    // 6. Reachability check: All units must be accessible from the feed
    // When N=2, feed->unit0 has a loop, but unit1 cannot be accessed
    int unreachable[] = {0,1,2,3,5,1,6,5,0,5,6};
    run_test(circuit5, unreachable, 11, false, "Unreachable unit from feed");

    // 7. Output diversity check: Each unit must be able to access at least two types of outputs
    // N=2, units[0] conc/tails both point to the exit 0 (index 2), and there is only one exit
    int poor_diversity[] = {0,1,4,2,3,1,3,1,5,5,6};
    run_test(circuit5, poor_diversity, 11, false, "Exit diversity failure");

    // 8. Valid circuit example: Satisfy all conditions, N=2
    // units: [conc=1→unit1, tails=2→outputA], [conc=2→outputA, tails=3→outputB]
    int valid2[] = {0, 1,2, 2,3}; 
    run_test(circuit2, valid2, 5, true,  "Valid circuit N=2");

    // 9. Valid circuit example: N=1 Basic Test
    int valid1[] = {0, 1,2};
    run_test(circuit1, valid1, 3, true, "Valid circuit N=1");

    std::cout << "All check_validity tests passed.\n";
    return 0;
}