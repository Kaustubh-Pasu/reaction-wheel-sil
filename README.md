# Reaction Wheel ADCS: Software-in-the-Loop Simulation

A C++17 simulation of a small satellite that turns itself by spinning a reaction wheel, built step by step toward a full single-axis attitude determination and control system (ADCS) with a Kalman filter.

**Status:** work in progress. The spacecraft and wheel dynamics model is done and tested. The controller and Kalman filter are next.

## What it models

A satellite can change where it points without thrusters by spinning a wheel inside it. When a motor torques the wheel one way, the satellite body turns the other way, because total angular momentum is conserved.

This project simulates that on one axis:

- **State:** wheel speed (rad/s), satellite spin rate (rad/s) and satellite angle (rad)
- **Inputs:** motor torque on the wheel (N·m) and a time step
- **Physics:** the motor torque, minus bearing friction between the wheel and the body, speeds up the wheel and pushes the body the opposite way. Each body's acceleration is torque divided by its own inertia, and the state is advanced with a fixed-step Euler update.
- **Default parameters:** satellite inertia 0.05 kg·m², wheel inertia 0.0005 kg·m², friction coefficient 1e-6 N·m·s/rad

## Architecture

```
include/rwsil/plant.hpp   PlantState, PlantParams and the step() function
src/plant.cpp             dynamics update (the "plant" in control terms)
app/main.cpp              demo executable (placeholder for the closed-loop run)
tests/                    GoogleTest unit tests
CMakeLists.txt            build, with GoogleTest pulled in by FetchContent
```

The dynamics live in a small library (`rwsil`) kept separate from the demo app, so the same model can be unit tested now and driven by flight-style controller and estimator code later. That separation is the software-in-the-loop idea: the control software runs against a simulated spacecraft instead of real hardware.

## Tests

- `Plant.TotalSpinStaysZero`: applies a constant 0.005 N·m motor torque for 1,000 steps of 1 ms, then checks that the wheel has spun up and that total angular momentum (wheel plus satellite) is still zero to within 1e-12. This is the physics sanity check: the satellite and wheel can only trade momentum, never create it.
- `Smoke.TestsRun`: confirms the test framework is wired up.

## Build and run

Needs CMake 3.20+ and a C++17 compiler. GoogleTest is downloaded automatically at configure time.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure   # run the unit tests
./build/rwsil_demo                           # demo app (currently prints a placeholder line)
```

## Roadmap

- [x] Project setup with CMake and GoogleTest
- [x] Single-axis spacecraft and reaction wheel dynamics, with a momentum conservation test
- [ ] Attitude controller that commands wheel torque to reach a target angle
- [ ] Kalman filter to estimate the satellite's angle and rate from noisy simulated measurements
- [ ] Closed-loop demo run that ties the plant, filter and controller together
