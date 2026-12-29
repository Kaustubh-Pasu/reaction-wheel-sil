#pragma once

namespace rwsil {

    struct PlantState {
        double wheel_speed = 0.0; // rad/s
        double sat_rate = 0.0; // rad/s, satellite's spin
        double sat_angle = 0.0; // rad
    };

    struct PlantParams{
        double sat_inertia = 0.05; // kg*m^2
        double wheel_inertia = 0.0005; // kg*m^2
        double friction = 0.000001; // N*m*s/rad
        double max_torque = 0.005; // N*m
        double max_wheel_speed = 300.0; // rad/s
    };

    void step(PlantState& state, const PlantParams& params, double motor_torque, double dt);
}