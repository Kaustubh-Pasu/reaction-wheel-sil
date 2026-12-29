#pragma once

#include <random>

namespace rwsil {

class Gyro {
public:
  explicit Gyro(unsigned seed);
  double read(double true_rate, double dt); // rad/s

private:
  std::mt19937 rng_;                                // random number generator
  std::normal_distribution<double> unit_{0.0, 1.0}; // noise, average 0
  double bias_ = 0.02;                              // rad/s
};

} // namespace rwsil