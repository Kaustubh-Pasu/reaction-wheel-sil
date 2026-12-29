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

TEST(AngleSensor, TenReadingsPerSecond) {
  rwsil::AngleSensor sensor(7);
  int count = 0;

  for (int i = 0; i < 1000; ++i) { // 1 second
    auto reading = sensor.read(1.0);
    if (reading) {
      ++count;
      EXPECT_NEAR(*reading, 1.0, 0.1);
    }
  }

  EXPECT_EQ(count, 10);
}