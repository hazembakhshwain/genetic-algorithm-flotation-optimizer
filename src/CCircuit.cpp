#include <vector>

#include <stdio.h>
#include <CUnit.h>
#include <CCircuit.h>

#include <functional>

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

    // 5. Exit diversity: each unit must be able to reach at least two of
    //    {Palusznium (N), Gormanium (N+1), Tails (N+2)}
    for (int i = 0; i < N; ++i) {
        std::vector<bool> seen_unit(N, false);
        bool seenA = false, seenB = false, seenT = false;
        std::function<void(int)> dfs2 = [&](int idx) {
            if (idx < 0) return;
            if (idx < N) {
                if (seen_unit[idx]) return;
                seen_unit[idx] = true;
                dfs2(units[idx].conc_num);
                dfs2(units[idx].tails_num);
            } else {
                if      (idx == N)   seenA = true;
                else if (idx == N+1) seenB = true;
                else if (idx == N+2) seenT = true;
            }
        };
        dfs2(i);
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