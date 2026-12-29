#include "rwsil/controller.hpp"

namespace rwsil {

double control(const Gains &gains, double target, double angle, double rate) {
  double error = target - angle;
  double wanted = gains.kp * error - gains.kd * rate;
  return -wanted;
}

} // namespace rwsil