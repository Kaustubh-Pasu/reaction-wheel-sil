#pragma once

#include <optional>

namespace rwsil {

class IImu {
public:
  virtual ~IImu() = default;
  virtual double read_gyro() = 0;                 // rad/s
  virtual std::optional<double> read_angle() = 0; // empty = no new reading
};

class IWheel {
public:
  virtual ~IWheel() = default;
  virtual void set_torque(double torque) = 0; // N*m
};

class IClock {
public:
  virtual ~IClock() = default;
  virtual double now() const = 0; // seconds since start
};

} // namespace rwsil