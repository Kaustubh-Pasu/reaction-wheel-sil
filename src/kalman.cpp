#include "rwsil/kalman.hpp"

namespace rwsil {

void Estimator::predict(double gyro_rate, double dt) {
  angle_ += (gyro_rate - bias_) * dt;

  // Without a correction, we get less sure
  p_angle_ += dt * (dt * p_bias_ - 2 * p_cross_) + 4e-9 * dt; // gyro noise
  p_cross_ -= dt * p_bias_;
  p_bias_ += 1e-8 * dt; // bias drift
}

void Estimator::correct(double measured_angle) {
  double total = p_angle_ + 0.0004;     // 0.0004 = sensor noise 0.02, squared
  double angle_gain = p_angle_ / total; // replaces your fixed 0.1
  double bias_gain = p_cross_ / total;  // negative
  double gap = measured_angle - angle_;

  angle_ += angle_gain * gap;
  bias_ += bias_gain * gap;

  // A reading makes us more sure (keep this order)
  p_bias_ -= bias_gain * p_cross_;
  p_cross_ *= 1 - angle_gain;
  p_angle_ *= 1 - angle_gain;
}

} // namespace rwsil