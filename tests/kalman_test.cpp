#include <gtest/gtest.h>

#include "rwsil/kalman.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"

TEST(Estimator, BeatsRawSensor) {
  rwsil::PlantState state;
  rwsil::PlantParams params;
  rwsil::Gyro gyro(1);
  rwsil::AngleSensor sensor(2);
  rwsil::Estimator estimator;

  double sensor_error = 0.0;
  double guess_error = 0.0;

  for (int i = 0; i < 30000; ++i) {
    double torque = i < 5000 ? 0.001 : 0.0;
    rwsil::step(state, params, torque, 0.001);
    estimator.predict(gyro.read(state.sat_rate, 0.001), 0.001);

    if (auto measured = sensor.read(state.sat_angle)) {
      estimator.correct(*measured);
      double s = *measured - state.sat_angle;
      double g = estimator.angle() - state.sat_angle;
      sensor_error += s * s;
      guess_error += g * g;
    }
  }

  // squared errors: 10x smaller means about 3x closer
  EXPECT_LT(guess_error, sensor_error / 10);
  EXPECT_NEAR(estimator.bias(), 0.02, 0.002); // it found the gyro bias
}