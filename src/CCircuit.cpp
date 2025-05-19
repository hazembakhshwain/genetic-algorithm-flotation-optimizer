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

    // 2. Index range check: each conc/tails target must be in [0, N+2)
    for (int i = 0; i < N; ++i) {
        int c = units[i].conc_num;
        int t = units[i].tails_num;
        if (c < 0 || c >= N+2 || t < 0 || t >= N+2) {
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
    std::vector<bool> visited(N, false);
    std::function<void(int)> dfs = [&](int idx) {
        if (idx < 0 || idx >= N) return;
        if (visited[idx]) return;
        visited[idx] = true;
        dfs(units[idx].conc_num);
        dfs(units[idx].tails_num);
    };
    dfs(feed_idx);
    for (int i = 0; i < N; ++i) {
        if (!visited[i]) return false;
    }

    // 5. Exit diversity: each unit must be able to reach at least two of
    //    {Palusznium (N), Gormanium (N+1), Tails (>= N+2)}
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
                else                 seenT = true;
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

  // Rewrite this to check the validity of the circuit vector
  // This is a dummy function that checks if the circuit vector is valid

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
  } else {
    // ...Potentially do something to indicate that you have seen an exit
  }
  
  //If tails_num does not point at a circuit outlet recursively call the function 

  if (this->units[unit_num].tails_num<this->units.size()) {
    mark_units(this->units[unit_num].tails_num); 
  } else {
    // ...Potentially do something to indicate that you have seen an exit
  }
}


int main() {
  // Example: 3 units, outlets at index 3 (Palusznium), 4 (Gormanium)
  // Each unit: {conc_num, tails_num}
  // Example circuit: unit 0 -> 1, 3; unit 1 -> 2, 4; unit 2 -> 3, 4
  int circuit_vector[] = {0, 1, 11, 2, 11, 3, 11, 4, 11, 5, 11, 6, 11,
				7, 11, 8, 11, 9, 11, 10, 11};
  int vector_size = sizeof(circuit_vector) / sizeof(int);

  Circuit circuit(10);
  bool valid = circuit.check_validity(vector_size, circuit_vector);

  if (valid) {
    printf("Circuit is valid.\n");
  } else {
    printf("Circuit is invalid.\n");
  }

  return 0;
}