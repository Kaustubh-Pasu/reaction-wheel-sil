#include <iostream>

#include "rwsil/kalman.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"

int main() {
  rwsil::PlantState state;
  rwsil::PlantParams params;
  rwsil::Gyro gyro(1);
  rwsil::AngleSensor sensor(2);
  rwsil::Estimator estimator;
  const double dt = 0.001;

  std::cout << "time,truth,sensor,guess\n"; // column names

  for (int i = 0; i < 30000; ++i) {
    double torque = i < 5000 ? 0.001 : 0.0;
    rwsil::step(state, params, torque, dt);
    estimator.predict(gyro.read(state.sat_rate, dt), dt);

    if (auto measured = sensor.read(state.sat_angle)) {
      estimator.correct(*measured);
      std::cout << i * dt << ',' << state.sat_angle << ',' << *measured << ','
                << estimator.angle() << '\n';
    }
  }
}