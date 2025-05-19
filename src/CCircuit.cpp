#include <vector>

#include <stdio.h>
#include <CUnit.h>
#include <CCircuit.h>

Circuit::Circuit(int num_units){
  this->units.resize(num_units);
}

bool Circuit::check_validity(int vector_size, int *circuit_vector)
{

  // Rewrite this to check the validity of the circuit vector
  // This is a dummy function that checks if the circuit vector is valid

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

Circuit::Circuit(int vector_size, int* circuit_vector,
                 int unit_parameters_size, double* unit_parameters) {
    int num_units = (vector_size - 1) / 2;
    this->units.resize(num_units);

    for (int i = 0; i < num_units; ++i) {
        units[i].conc_num = circuit_vector[1 + 2 * i];
        units[i].tails_num = circuit_vector[1 + 2 * i + 1];

        if (unit_parameters && i < unit_parameters_size) {
            units[i].volume *= unit_parameters[i];
        }
    }

    // Feed input is stored in last element of circuit_vector
    int feed_target = circuit_vector[0];  // Feed is at index 0
    if (feed_target >= 0 && feed_target < num_units) {
        units[feed_target].input_stream = {8.0, 12.0, 80.0};  // P, G, W
    }
}


