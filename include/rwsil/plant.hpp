#pragma once

namespace rwsil {

    struct PlantState {
        double wheel_speed = 0.0; // rad/s
        double sat_rate = 0.0; // rad/s, satellite's spin
        double sat_angle = 0.0; // rad
    };

    struct PlantParamsP{
        double sat_inertia = 0.0; // kg*m^2
        double wheel_inertia = 0.0005; // kg*m^2
        double friction = 0.000001; // N*m*s/rad
    };

    void step(PlantState& state, const PlantParamsP& params, double motor_torque, double dt);
}