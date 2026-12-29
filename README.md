<div align="center">

# Reaction Wheel ADCS

**A simulated satellite that works out where it's pointing from bad sensors, then turns itself by spinning a wheel.**

![C++17](https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white)
![CMake 3.20+](https://img.shields.io/badge/CMake-3.20%2B-064F8C?logo=cmake&logoColor=white)
![GoogleTest](https://img.shields.io/badge/tests-GoogleTest-4285F4)
![Software in the loop](https://img.shields.io/badge/software--in--the--loop-simulated-e76624)

<img src="docs/images/demo.gif" alt="Animation of a simulated satellite turning 1 radian while its reaction wheel spins the opposite way, next to a live plot of the angle" width="900">

[Results](#results) · [How it works](#how-it-works) · [Run it](#run-it) · [Tests](#tests) · [Roadmap](#roadmap)

</div>

Satellites can turn without thrusters. Spin a wheel inside the body one way and the body turns the other way, because total angular momentum stays the same.

This project simulates that on one axis, in C++17, along with the control software that does the steering. The software never uses the true angle. It gets a gyro that drifts and an angle sensor that is noisy and slow, combines them with a Kalman filter, and commands the wheel motor 1,000 times per simulated second. Running control code against a simulated spacecraft like this is called software-in-the-loop (SIL) testing.

## Results

The demo asks the satellite to turn 1 rad (about 57°) from rest.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/response_dark.png">
  <img src="docs/images/response_light.png" alt="Top: the satellite angle rises to the 1 rad target and stays there. Bottom: the Kalman estimate error stays near zero while sensor errors scatter up to 0.05 rad">
</picture>

| Measured over the 30 s demo run | Value |
| --- | --- |
| Time to get within 0.02 rad of the target and stay there | 6.9 s |
| Overshoot | 0.015 rad (1.5%) |
| Largest pointing error after 15 s | 0.0054 rad (0.31°) |
| Angle sensor error, RMS | 0.0203 rad (1.16°) |
| Kalman estimate error, RMS | 0.0040 rad (0.23°) |
| Peak wheel speed | 24.4 rad/s, 8% of the limit |

### Tuning the controller

The first version pushed and braked with equal gains (`kp = kd = 0.02`) and swung 36% past the target. Raising the braking gain `kd` to 0.05 cut the overshoot to 1.5%, and the satellite settled in 6.9 s instead of 19.8 s.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/tuning_dark.png">
  <img src="docs/images/tuning_light.png" alt="With kd at 0.02 the angle peaks at 1.36 rad and oscillates. With kd at 0.05 it peaks at 1.015 rad and settles">
</picture>

### Inside the loop

The motor starts at its torque limit, reverses to brake, then makes small corrections. Meanwhile the filter works out the gyro's bias, which nobody tells it.

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/internals_dark.png">
  <img src="docs/images/internals_light.png" alt="Three plots over 30 seconds: motor torque, wheel speed, and the estimated gyro bias converging to 0.02 rad/s">
</picture>

### Different noise, same result

The demo uses fixed random seeds, so one good run could be luck. Repeating it with 1,000 other seed pairs gave:

| Across 1,000 runs | Median | Worst |
| --- | --- | --- |
| Kalman estimate error, RMS | 0.0045 rad | 0.0107 rad |
| Highest angle reached (target 1.0) | 1.015 rad | 1.037 rad |
| Largest pointing error after 15 s | 0.0050 rad | 0.0150 rad |

<picture>
  <source media="(prefers-color-scheme: dark)" srcset="docs/images/seeds_dark.png">
  <img src="docs/images/seeds_light.png" alt="Histogram of RMS error for 1,000 runs. Kalman estimate errors cluster near 0.0045 rad and sensor errors near 0.020 rad, with no overlap">
</picture>

<sub>Wheel speed, torque, bias, the <code>kd = 0.02</code> comparison and the 1,000-seed runs come from <a href="tools/experiments.cpp"><code>tools/experiments.cpp</code></a>, which runs the same loop as the demo. See <a href="#run-it">Run it</a>.</sub>

## How it works

```mermaid
flowchart LR
  subgraph World["Simulated world"]
    P["Plant<br/>satellite + wheel physics"] --> S["Sensors<br/>gyro, 1000 Hz<br/>angle, 10 Hz"]
  end
  subgraph Brain["Control software"]
    K["Kalman filter<br/>angle + gyro bias"] --> C["PD controller<br/>wheel torque"]
  end
  S -- "IImu" --> K
  C -- "IWheel" --> P
```

**Plant** ([`plant.cpp`](src/plant.cpp)). Tracks wheel speed, satellite spin rate and satellite angle in 1 ms steps. It includes bearing friction, a motor torque limit and a wheel speed limit. Whatever momentum the wheel gains, the body loses.

**Sensors** ([`sensors.cpp`](src/sensors.cpp)). The gyro is fast, but it has a slowly wandering bias, so adding up its readings drifts away from the truth. The angle sensor doesn't drift, but each reading is noisy and there are only 10 per second. Both are seeded, so every run is repeatable.

**Kalman filter** ([`kalman.cpp`](src/kalman.cpp)). Every millisecond it moves its angle guess forward using the gyro rate minus the bias it has learned. When an angle reading arrives, it corrects both the angle and the bias, weighted by how sure it is of each.

**PD controller** ([`controller.cpp`](src/controller.cpp)). Pushes toward the target and brakes against the spin:

$$\tau_{body} = k_p\,(\theta_{target} - \hat\theta) - k_d\,\hat\omega \qquad\qquad \tau_{wheel} = -\tau_{body}$$

**Interfaces** ([`interfaces.hpp`](include/rwsil/interfaces.hpp)). `IImu`, `IWheel` and `IClock` mark the boundary between the control software and the world. The simulated versions are in [`sim.hpp`](include/rwsil/sim.hpp).

<details>
<summary><b>All simulation parameters</b></summary>

| Parameter | Value |
| --- | --- |
| Satellite inertia | 0.05 kg·m² |
| Wheel inertia | 0.0005 kg·m² |
| Bearing friction | 1e-6 N·m·s/rad |
| Motor torque limit | ±0.005 N·m |
| Wheel speed limit | ±300 rad/s |
| Time step | 1 ms |
| Gyro noise (standard deviation) | 0.002 rad/s |
| Gyro bias | starts at 0.02 rad/s, then drifts randomly |
| Angle sensor noise (standard deviation) | 0.02 rad |
| Angle sensor rate | 10 Hz |
| Controller gains | `kp` = 0.02 N·m/rad, `kd` = 0.05 N·m·s/rad |

</details>

<details>
<summary><b>Project layout</b></summary>

```
app/main.cpp           closed-loop demo, prints CSV
include/rwsil/
  plant.hpp            satellite and wheel state, limits, step()
  sensors.hpp          simulated gyro and angle sensor
  kalman.hpp           angle and bias estimator
  controller.hpp       PD gains and control()
  interfaces.hpp       IImu, IWheel, IClock
  sim.hpp              simulated versions of the interfaces
src/                   implementations
tests/                 GoogleTest unit and closed-loop tests
tools/experiments.cpp  logs every signal, runs many noise seeds
scripts/plot.py        plots a run from its CSV
scripts/readme_figures.py  draws the graphs and GIF on this page
docs/images/           figures used here
```

</details>

## Run it

You need CMake 3.20+ and a C++17 compiler. The first configure downloads GoogleTest.

```bash
git clone https://github.com/Kaustubh-Pasu/reaction-wheel-sil.git
cd reaction-wheel-sil
cmake -S . -B build
cmake --build build
./build/rwsil_demo > build/run.csv
```

The demo writes one row per angle sensor reading, 300 in total. All angles are in radians:

```
time,truth,sensor,guess
0.099,0.000504966,0.0137439,0.0133109
0.199,0.00200973,0.00153844,0.0092068
0.299,0.00451409,-0.00473375,0.00705766
...
29.899,1.00378,1.00129,1.00356
29.999,1.00366,1.02603,1.00384
```

To plot it, run this from the repo root:

```bash
pip install matplotlib
python3 scripts/plot.py    # also saves build/angle.png
```

<details>
<summary><b>What the plot looks like</b></summary>

![Output of scripts/plot.py for the tuned controller](docs/images/controller_tuned.png)

</details>

To get the extra data behind the results above:

```bash
./build/rwsil_experiments log > build/log.csv             # every signal from one run
./build/rwsil_experiments log 0.02 > build/log_before.csv # same run, before tuning
./build/rwsil_experiments seeds 1000 > build/seeds.csv    # 1,000 runs with different noise
python3 scripts/readme_figures.py                         # redraws the graphs and GIF above
```

To try a different turn, change `target` in [`app/main.cpp`](app/main.cpp). The gains are in [`controller.hpp`](include/rwsil/controller.hpp).

## Tests

```bash
ctest --test-dir build --output-on-failure
```

| Test | What it checks |
| --- | --- |
| `Plant.TotalSpinStaysZero` | Total angular momentum stays at zero, within 1e-12, while the motor runs |
| `Plant.RespectsMotorAndSpeedLimits` | Torque and wheel speed stop at their limits, and momentum still balances |
| `Gyro.SameSeedSameReadings` | The same seed gives identical noise |
| `Gyro.AverageShowsBias` | A still satellite's gyro readings average out to the bias |
| `AngleSensor.TenReadingsPerSecond` | Readings arrive at 10 Hz and land near the true angle |
| `Estimator.BeatsRawSensor` | The filter's total squared error is under a tenth of the sensor's, and it finds the gyro bias |
| `Controller.TurnsToTargetAndStays` | The full loop never passes 1.05 rad, and from 15 s on stays within 0.02 rad of the target |
| `Smoke.TestsRun` | The test setup itself works |

## Roadmap

- [x] Satellite and reaction wheel physics with motor limits
- [x] Noisy, repeatable gyro and angle sensor
- [x] Kalman filter for angle and gyro bias
- [x] PD controller that reaches the target and holds it
- [x] Interfaces between the control software and the simulation
- [ ] **Next:** cut off the angle sensor mid-run, notice it, switch to a safe mode, and recover when readings return

The model covers a single axis and has no outside disturbances such as drag or solar pressure. Everything here is simulated and hasn't been run on hardware.
