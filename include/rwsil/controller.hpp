#pragma once

namespace rwsil {

struct Gains {
  double kp = 0.02; // push strength: N·m per rad of error
  double kd = 0.05; // brake strength: N·m per rad/s of spin
};

double control(const Gains &gains, double target, double angle, double rate);

} // namespace rwsil