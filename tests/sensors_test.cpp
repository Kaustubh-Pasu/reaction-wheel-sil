#include <gtest/gtest.h>

#include "rwsil/sensors.hpp"

TEST(Gyro, SameSeedSameReadings) {
  rwsil::Gyro a(42);
  rwsil::Gyro b(42);

  for (int i = 0; i < 100; ++i) {
    EXPECT_EQ(a.read(0.0, 0.001), b.read(0.0, 0.001));
  }
}

TEST(Gyro, AverageShowsBias) {
  rwsil::Gyro gyro(42);
  double sum = 0.0;

  for (int i = 0; i < 10000; ++i) {
    sum += gyro.read(0.0, 0.001); // satellite is still
  }

  EXPECT_NEAR(sum / 10000, 0.02, 0.002);
}