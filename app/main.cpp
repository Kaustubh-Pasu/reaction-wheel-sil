#include <iostream>

#include "rwsil/controller.hpp"
#include "rwsil/kalman.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"

int main() {
  rwsil::PlantState state;
  rwsil::PlantParams params;
  rwsil::Gyro gyro(1);
  rwsil::AngleSensor sensor(2);
  rwsil::Estimator estimator;
  rwsil::Gains gains;
  const double dt = 0.001;
  const double target = 1.0; // rad

  std::cout << "time,truth,sensor,guess\n"; // column names

  for (int i = 0; i < 30000; ++i) {
    // Brain: read and guess
    double gyro_rate = gyro.read(state.sat_rate, dt);
    estimator.predict(gyro_rate, dt);
    auto measured = sensor.read(state.sat_angle);
    if (measured) {
      estimator.correct(*measured);
    }

    // Brain: decide
    double rate = gyro_rate - estimator.bias();
    double torque = rwsil::control(gains, target, estimator.angle(), rate);

    // World: move
    rwsil::step(state, params, torque, dt);

    if (measured) {
      std::cout << i * dt << ',' << state.sat_angle << ',' << *measured << ','
                << estimator.angle() << '\n';
    }
  }
}