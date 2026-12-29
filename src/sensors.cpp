#include "rwsil/sensors.hpp"

#include <cmath>

namespace rwsil {

Gyro::Gyro(unsigned seed) : rng_(seed) {}

double Gyro::read(double true_rate, double dt) {
  bias_ = bias_ + 0.0001 * std::sqrt(dt) * unit_(rng_);
  double noise = 0.002 * unit_(rng_);
  return true_rate + bias_ + noise;
}

} // namespace rwsil