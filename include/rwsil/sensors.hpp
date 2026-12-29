#pragma once

#include <optional>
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

class AngleSensor {
public:
  explicit AngleSensor(unsigned seed);
  std::optional<double> read(double true_angle); // call once every 1 ms

private:
  std::mt19937 rng_;
  std::normal_distribution<double> unit_{0.0, 1.0};
  int steps_ = 0; // calls since the last reading
};

} // namespace rwsil