#pragma once

namespace rwsil {

class Estimator {
public:
  void predict(double gyro_rate, double dt); // every step
  void correct(double measured_angle);       // only when a reading arrives
  double angle() const { return angle_; }

private:
  double angle_ = 0.0; // rad, the current guess
};

} // namespace rwsil