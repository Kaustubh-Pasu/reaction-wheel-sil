// Runs the same closed loop as app/main.cpp, for the extra README data.
//
//   rwsil_experiments log [kd]       one run, every signal, as CSV
//   rwsil_experiments seeds [count]  many runs with different noise, one CSV
//                                    row of results per run

#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <iostream>
#include <string>

#include "rwsil/controller.hpp"
#include "rwsil/kalman.hpp"
#include "rwsil/plant.hpp"
#include "rwsil/sensors.hpp"

namespace {

constexpr double kDt = 0.001;       // s
constexpr double kTarget = 1.0;     // rad
constexpr int kSteps = 30000;       // 30 s
constexpr int kSettledStep = 15000; // from 15 s on, it should be holding still
constexpr int kLogEvery = 20;       // log every 20 ms

struct Results {
  double peak_angle = 0.0;      // rad
  double max_late_error = 0.0;  // rad, after 15 s
  double max_late_rate = 0.0;   // rad/s, after 15 s
  double sensor_rms = 0.0;      // rad
  double estimate_rms = 0.0;    // rad
  double final_bias = 0.0;      // rad/s, estimated
  double max_wheel_speed = 0.0; // rad/s
};

Results run(unsigned gyro_seed, unsigned angle_seed, const rwsil::Gains &gains,
            bool log) {
  rwsil::PlantState state;
  rwsil::PlantParams params;
  rwsil::Gyro gyro(gyro_seed);
  rwsil::AngleSensor angle_sensor(angle_seed);
  rwsil::Estimator estimator;

  Results results;
  double sensor_sum = 0.0;   // squared errors
  double estimate_sum = 0.0; // squared errors
  int readings = 0;

  if (log) {
    std::cout << "time,truth,sensor,guess,rate,bias,torque,wheel_speed\n";
  }

  for (int i = 0; i < kSteps; ++i) {
    // Brain: read, guess, decide
    double gyro_rate = gyro.read(state.sat_rate, kDt);
    estimator.predict(gyro_rate, kDt);
    auto measured = angle_sensor.read(state.sat_angle);
    if (measured) {
      estimator.correct(*measured);
    }
    double torque = rwsil::control(gains, kTarget, estimator.angle(),
                                   gyro_rate - estimator.bias());

    // World: move
    rwsil::step(state, params, torque, kDt);

    // Measure how it went
    results.peak_angle = std::max(results.peak_angle, state.sat_angle);
    results.max_wheel_speed =
        std::max(results.max_wheel_speed, std::abs(state.wheel_speed));
    if (i >= kSettledStep) {
      results.max_late_error =
          std::max(results.max_late_error, std::abs(state.sat_angle - kTarget));
      results.max_late_rate =
          std::max(results.max_late_rate, std::abs(state.sat_rate));
    }
    if (measured) {
      double sensor_error = *measured - state.sat_angle;
      double estimate_error = estimator.angle() - state.sat_angle;
      sensor_sum += sensor_error * sensor_error;
      estimate_sum += estimate_error * estimate_error;
      ++readings;
    }

    if (log && (measured || i % kLogEvery == 0)) {
      std::cout << i * kDt << ',' << state.sat_angle << ',';
      if (measured) { // blank when there is no new reading
        std::cout << *measured;
      }
      // Log the torque the motor can really give, after its limit
      std::cout << ',' << estimator.angle() << ',' << state.sat_rate << ','
                << estimator.bias() << ','
                << std::clamp(torque, -params.max_torque, params.max_torque)
                << ',' << state.wheel_speed << '\n';
    }
  }

  results.sensor_rms = std::sqrt(sensor_sum / readings);
  results.estimate_rms = std::sqrt(estimate_sum / readings);
  results.final_bias = estimator.bias();
  return results;
}

void run_seeds(int count) {
  std::cout << "gyro_seed,angle_seed,peak_angle,max_late_error,max_late_rate,"
               "sensor_rms,estimate_rms,final_bias,max_wheel_speed\n";

  for (int i = 0; i < count; ++i) {
    unsigned gyro_seed = 1000 + 2 * i;
    unsigned angle_seed = gyro_seed + 1;
    Results r = run(gyro_seed, angle_seed, rwsil::Gains{}, false);
    std::cout << gyro_seed << ',' << angle_seed << ',' << r.peak_angle << ','
              << r.max_late_error << ',' << r.max_late_rate << ','
              << r.sensor_rms << ',' << r.estimate_rms << ',' << r.final_bias
              << ',' << r.max_wheel_speed << '\n';
  }
}

} // namespace

int main(int argc, char **argv) {
  std::string mode = argc > 1 ? argv[1] : "";

  if (mode == "log") {
    rwsil::Gains gains;
    if (argc > 2) {
      gains.kd = std::atof(argv[2]);
    }
    run(1, 2, gains, true); // same seeds as the demo
    return 0;
  }

  if (mode == "seeds") {
    run_seeds(argc > 2 ? std::atoi(argv[2]) : 1000);
    return 0;
  }

  std::cerr << "usage: rwsil_experiments log [kd]\n"
               "       rwsil_experiments seeds [count]\n";
  return 1;
}
