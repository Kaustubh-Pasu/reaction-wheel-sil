#include <gtest/gtest.h>

#include "rwsil/controller.hpp"
#include "rwsil/kalman.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"

TEST(Controller, TurnsToTargetAndStays) {
  rwsil::PlantState state;
  rwsil::PlantParams params;
  rwsil::Gyro gyro(1);
  rwsil::AngleSensor sensor(2);
  rwsil::Estimator estimator;
  rwsil::Gains gains;

  for (int i = 0; i < 30000; ++i) { // 30 seconds
    double gyro_rate = gyro.read(state.sat_rate, 0.001);
    estimator.predict(gyro_rate, 0.001);
    if (auto measured = sensor.read(state.sat_angle)) {
      estimator.correct(*measured);
    }

    double torque = rwsil::control(gains, 1.0, estimator.angle(),
                                   gyro_rate - estimator.bias());
    rwsil::step(state, params, torque, 0.001);

    EXPECT_LT(state.sat_angle, 1.05); // never overshoots much

    if (i >= 15000) { // after 15 s: on target and holding still
      ASSERT_NEAR(state.sat_angle, 1.0, 0.02);
      ASSERT_NEAR(state.sat_rate, 0.0, 0.005);
    }
  }
}