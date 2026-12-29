#pragma once

namespace rwsil {

class Estimator {
public:
  void predict(double gyro_rate, double dt); // every step
  void correct(double measured_angle);       // only when a reading arrives
  double angle() const { return angle_; }
  double bias() const { return bias_; }

private:
  double angle_ = 0.0; // rad, guess
  double bias_ = 0.0;  // rad/s, guessed gyro bias

  // How unsure the filter is (bigger = less sure)
  double p_angle_ = 0.01;
  double p_bias_ = 0.001;
  double p_cross_ = 0.0; // how the two errors are linked
};

} // namespace rwsil