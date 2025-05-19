/** Header for the circuit class
 *
 * This header defines the circuit class and its associated functions
 *
*/

#pragma once

#include "CUnit.h"

#include <vector>

class Circuit {
  public:
    Circuit(int num_units);
    Circuit(int vector_size, int* circuit_vector,
            int unit_parameters_size = 0, double* unit_parameters = nullptr);
    static bool check_validity(int vector_size, int *);
    static bool check_validity(int vector_size, int *,
                               int unit_parameters_size, double *unit_parameters);
  private:
    void mark_units(int unit_num);
  public:
      const std::vector<CUnit>& get_units() const;
      std::vector<CUnit> units;
};

