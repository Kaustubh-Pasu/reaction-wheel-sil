#include "rwsil/sensors.hpp"

#include <cmath>

namespace rwsil {

Gyro::Gyro(unsigned seed) : rng_(seed) {}

double Gyro::read(double true_rate, double dt) {
  bias_ = bias_ + 0.0001 * std::sqrt(dt) * unit_(rng_);
  double noise = 0.002 * unit_(rng_);
  return true_rate + bias_ + noise;
}

AngleSensor::AngleSensor(unsigned seed) : rng_(seed) {}

std::optional<double> AngleSensor::read(double true_angle) {
  steps_ += 1;

  if (steps_ < 100) {
    return std::nullopt;
  }

  steps_ = 0;
  return true_angle + 0.02 * unit_(rng_);
}

} // namespace rwsil