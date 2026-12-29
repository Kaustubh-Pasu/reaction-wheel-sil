#include "rwsil/kalman.hpp"

namespace rwsil {

void Estimator::predict(double gyro_rate, double dt) {
  angle_ += gyro_rate * dt;
}

void Estimator::correct(double measured_angle) {
  angle_ += 0.1 * (measured_angle - angle_);
}

} // namespace rwsil