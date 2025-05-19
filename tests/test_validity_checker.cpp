#include <iostream>

#include "CUnit.h"
#include "CCircuit.h"

int main() {
  // Example: 3 units, outlets at index 3 (Palusznium), 4 (Gormanium)
  // Each unit: {conc_num, tails_num}
  // Example circuit: unit 0 -> 1, 3; unit 1 -> 2, 4; unit 2 -> 3, 4

//   int circuit_vector[] = {0, 1, 11, 2, 11, 3, 11, 4, 11, 5, 11, 6, 11,
// 				7, 11, 8, 11, 9, 11, 10, 11};
  
  int circuit_vector[] = {0, 1, 2, 3, 4, 0, 3, 7, 5, 0, 6};
//   int circuit_vector[] = {1, 2, 3, 0, 3, 4, 3, 0, 6};
//   int circuit_vector[] = {0, 1, 2, 3, 0, 4, 5};

  double parameters[5] = {1.0, 0.0, 1.0, 1.0, 0.5}; 
  int vector_size = sizeof(circuit_vector) / sizeof(int);
  int num_unit = (vector_size - 1) / 2;

  Circuit circuit(num_unit);
  bool valid = circuit.check_validity(vector_size, circuit_vector);

  if (valid) {
    printf("Circuit is valid.\n");
  } else {
    printf("Circuit is invalid.\n");
  }

  bool valid_1 = circuit.check_validity(vector_size, circuit_vector, 5, parameters);

  if (valid_1) {
    printf("Circuit is valid.\n");
  } else {
    printf("Circuit is invalid.\n");
  }

  return 0;
}

// int main(int argc, char * argv[]){

//         int valid[] = {0, 1, 2, 2};
//         int invalid[] = {0, 1, 0, 2};

//     Circuit circuit(3);

// 	std::cout << "check_validity({0,1,2}):\n";
//         if (circuit.check_validity(sizeof(valid), valid))
// 	    std::cout  << "pass\n";
// 	else {
// 	    std::cout << "fail\n";
//         return 1;
//     }

// /*      
// 	std::cout << "Check_Validity({0,2,2}):\n";
//         if (Check_Validity(invalid))
//             std::cout << "fail\n";
//         else
//             std::cout << "pass\n";
// */

//     return 0; // return 0 if all tests pass
// }
