#pragma once

#include <array>
#include <string>

// Materials by index: 0 = Palusznium, 1 = Gormanium, 2 = Waste
constexpr int MATERIAL_COUNT = 3;

class CUnit {
 public:
  // Routing
  int conc_num;   // Destination for concentrate
  int tails_num;  // Destination for tailings
  bool mark = false;

  // Flow variables
  std::array<double, MATERIAL_COUNT> input_stream{};   // kg/s of each material
  std::array<double, MATERIAL_COUNT> conc_stream{};    // output to concentrate
  std::array<double, MATERIAL_COUNT> tails_stream{};   // output to tailings

  // Unit configuration
  double volume = 10.0;  // m³, default (can be scaled)
  
  // Compute output flow based on kinetics
  void compute_output_streams(const std::array<double, MATERIAL_COUNT>& rate_constants);

};
