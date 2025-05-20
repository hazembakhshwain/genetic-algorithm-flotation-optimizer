#include <vector>

#include <stdio.h>
#include <CUnit.h>
#include <CCircuit.h>

Circuit::Circuit(int num_units){
  this->units.resize(num_units);
}

bool Circuit::check_validity(int vector_size, int *circuit_vector)
{
    // Must be odd: one feed index + two entries per unit
    if (vector_size < 3 || (vector_size % 2) != 1) {
        return false;
    }
    int N = (vector_size - 1) / 2;

    // 0. Extract and validate feed target
    int feed_idx = circuit_vector[0];
    if (feed_idx < 0 || feed_idx >= N) {
        return false;
    }

    // 1. Rebuild internal units from the remaining pairs
    units.clear();
    units.resize(N);
    for (int i = 0; i < N; ++i) {
        units[i].conc_num  = circuit_vector[1 + 2*i];
        units[i].tails_num = circuit_vector[1 + 2*i + 1];
    }

    // 2. Index range check: each conc/tails target must be in [0, N+3)
    for (int i = 0; i < N; ++i) {
        int c = units[i].conc_num;
        int t = units[i].tails_num;
        if (c < 0 || c >= N+3 || t < 0 || t >= N+3) {
            return false;
        }
    }

    // 3. No self-loops and no dual-target to same unit
    for (int i = 0; i < N; ++i) {
        int c = units[i].conc_num;
        int t = units[i].tails_num;
        if (c == i || t == i) return false;
        if (c == t)         return false;
    }

    // 4. Reachability from feed
    for (int i = 0; i < N; ++i) {
        units[i].mark = false;
    }
    mark_units(feed_idx);
    for (int i = 0; i < N; ++i) {
        if (!units[i].mark) return false;
    }

    // 5. Exit diversity: each unit must reach at least two of {N, N+1, N+2}
    for (int start = 0; start < N; ++start) {
        for (int k = 0; k < N; ++k) {
            units[k].mark = false;
        }
        
        mark_units(start);

        bool seenA = false, seenB = false, seenT = false;
        
        for (int j = 0; j < N; ++j) {
            if (!units[j].mark) continue;
            int c = units[j].conc_num;
            int t = units[j].tails_num;
            if      (c == N)   seenA = true;
            else if (c == N+1) seenB = true;
            else if (c == N+2) seenT = true;
            if      (t == N)   seenA = true;
            else if (t == N+1) seenB = true;
            else if (t == N+2) seenT = true;
        }
        int count = (seenA ? 1 : 0) + (seenB ? 1 : 0) + (seenT ? 1 : 0);
        if (count < 2) return false;
    }

    return true;
}

bool Circuit::check_validity(int vector_size, int *circuit_vector,
                              int num_parameters, double *parameters)
                              
{
  // 1. Validate circuit topology
  if (!check_validity(vector_size, circuit_vector)) {
      return false;
  }

  // 2. One parameter per unit
  int N = (vector_size - 1) / 2;
  if (num_parameters != N) {
      return false;
  }

  // 3. Validate each parameter is in [0, 1]
  for (int i = 0; i < N; ++i) {
      if (parameters[i] < 0.0 || parameters[i] > 1.0) {
          return false;
      }
  }

  return true;
}

void Circuit::mark_units(int unit_num) {

  if (this->units[unit_num].mark) return;

  this->units[unit_num].mark = true;

  //If we have seen this unit already exit
  //Mark that we have now seen the unit

  //If conc_num does not point at a circuit outlet recursively call the function
  if (this->units[unit_num].conc_num<this->units.size()) {
    mark_units(this->units[unit_num].conc_num);
  }
  
  //If tails_num does not point at a circuit outlet recursively call the function 

  if (this->units[unit_num].tails_num<this->units.size()) {
    mark_units(this->units[unit_num].tails_num);
  }
}

Circuit::Circuit(int vector_size, int* circuit_vector,
                 int unit_parameters_size, double* unit_parameters) {
    int num_units = (vector_size - 1) / 2;
    this->units.resize(num_units);
    const double V_min = 2.5;
    const double V_max = 20.0;

    for (int i = 0; i < num_units; ++i) {
        units[i].conc_num = circuit_vector[1 + 2 * i];
        units[i].tails_num = circuit_vector[1 + 2 * i + 1];

        double beta = unit_parameters && i < unit_parameters_size ? unit_parameters[i] : 1.0;
        units[i].volume = V_min + (V_max - V_min) * beta;
    }

    // Feed input is stored in last element of circuit_vector
    int feed_target = circuit_vector[0];  // Feed is at index 0
    if (feed_target >= 0 && feed_target < num_units) {
        units[feed_target].input_stream = {8.0, 12.0, 80.0};  // P, G, W
    }
}


