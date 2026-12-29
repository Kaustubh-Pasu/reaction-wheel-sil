#include "rwsil/plant.hpp"
#include <algorithm>

namespace rwsil {
void step(PlantState &state, const PlantParams &params, double motor_torque,
          double dt) {
  double applied_torque =
      std::clamp(motor_torque, -params.max_torque, params.max_torque);
  double friction_torque =
      params.friction * (state.wheel_speed - state.sat_rate);
  double wheel_torque = applied_torque - friction_torque;
  double wheel_acceleration = wheel_torque / params.wheel_inertia;
  double new_wheel_speed =
      std::clamp(state.wheel_speed + wheel_acceleration * dt,
                 -params.max_wheel_speed, params.max_wheel_speed);
  double wheel_speed_change = new_wheel_speed - state.wheel_speed;
  double sat_speed_change =
      -wheel_speed_change * params.wheel_inertia / params.sat_inertia;
  state.wheel_speed = new_wheel_speed;
  state.sat_rate += sat_speed_change;
  state.sat_angle += state.sat_rate * dt;
}
} // namespace rwsil