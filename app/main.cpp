#include <iostream>

#include "rwsil/controller.hpp"
#include "rwsil/kalman.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"
#include "rwsil/sim.hpp"

int main() {
  rwsil::PlantState state;
  rwsil::PlantParams params;
  const double dt = 0.001;
  const double target = 1.0; // rad

  // Simulated hardware
  rwsil::SimImu imu(state, dt);
  rwsil::SimWheel wheel;
  rwsil::SimClock clock;

  // Brain
  rwsil::Estimator estimator;
  rwsil::Gains gains;

  std::cout << "time,truth,sensor,guess\n"; // column names

  for (int i = 0; i < 30000; ++i) {
    // Brain: read and guess
    double gyro_rate = imu.read_gyro();
    estimator.predict(gyro_rate, dt);
    auto measured = imu.read_angle();
    if (measured) {
      estimator.correct(*measured);
    }

    // Brain: decide
    double rate = gyro_rate - estimator.bias();
    wheel.set_torque(
        rwsil::control(gains, target, estimator.angle(), rate));

    // World: move
    rwsil::step(state, params, wheel.torque(), dt);

    if (measured) {
      std::cout << clock.now() << ',' << state.sat_angle << ',' << *measured
                << ',' << estimator.angle() << '\n';
    }
    clock.advance(dt);
  }
}