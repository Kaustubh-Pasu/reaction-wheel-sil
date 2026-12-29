#pragma once

#include "rwsil/interfaces.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"

namespace rwsil {

class SimWheel : public IWheel {
public:
  void set_torque(double torque) override { torque_ = torque; }
  double torque() const { return torque_; }

private:
  double torque_ = 0.0; // N*m, last command
};

class SimClock : public IClock {
public:
  double now() const override { return time_; }
  void advance(double dt) { time_ += dt; }

private:
  double time_ = 0.0; // s
};

class SimImu : public IImu {
public:
  SimImu(const PlantState &state, double dt) : state_(state), dt_(dt) {}

  double read_gyro() override { return gyro_.read(state_.sat_rate, dt_); }
  std::optional<double> read_angle() override {
    return angle_sensor_.read(state_.sat_angle);
  }

private:
  const PlantState &state_; // the true world, read only
  double dt_;
  Gyro gyro_{1}; // seeds, same as main.cpp
  AngleSensor angle_sensor_{2};
};

} // namespace rwsil