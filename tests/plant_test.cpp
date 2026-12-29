#include <gtest/gtest.h>
#include "rwsil/plant.hpp"

TEST(Plant, TotalSpinStaysZero){
    rwsil::PlantState state;
    rwsil::PlantParams params;

    for (int i = 0; i < 1000; ++i) {
        rwsil::step(state, params, 0.005, 0.001);
    }

    double total = params.wheel_inertia * state.wheel_speed + params.sat_inertia * state.sat_rate;

    EXPECT_GT(state.wheel_speed, 1.0);
    EXPECT_NEAR(total, 0.0, 1e-12);
}

TEST(Plant, RespectsMotorAndSpeedLimits) {
  rwsil::PlantState state;
  rwsil::PlantParams params;

  rwsil::step(state, params, 1.0, 0.001);
  EXPECT_NEAR(state.wheel_speed, 0.01, 1e-9);

  for (int i = 0; i < 100000; ++i) {
    rwsil::step(state, params, 1.0, 0.001);
  }

  double total = params.wheel_inertia * state.wheel_speed +
                 params.sat_inertia * state.sat_rate;

  EXPECT_NEAR(state.wheel_speed, 300.0, 1e-9);
  EXPECT_NEAR(total, 0.0, 1e-9);
}