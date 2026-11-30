#include "lift.h"
#include <cmath>
using namespace entered_devices;

double lift::rel_max = lift::max_revs;
double lift::rel_min = 0;

void lift::recalibrate_min() {
    rel_min = lift_motor1.position(vex::rev);
    rel_max = lift::rel_min + lift::max_revs;
}

pid lift_pid = pid(1,1,1);
bool lift::moveTo(double percen, double dt) {
    double target = lift::rel_min + (percen * lift::max_revs);

    double position = lift_motor1.position(vex::rev);
    double displacement = target - position;

    // Check if target has been reached
    if ((displacement) < move_acc_threshold) {
        lift_motors.stop(vex::brake);
        return false;
    }

    // Calculate PID output
    float velocity = lift_pid.calculate(target, position, dt);

    // Convert PID output to motor percentage
    int vel_percent = static_cast<int>(clamp(
        (velocity / entered_devices::max_motor_speed) * 100.0,
        -100.0,
        100.0
    ));

    lift_motors.setVelocity(std::abs(vel_percent), vex::percent);

    // Set motor direction
    if (vel_percent > 0) {
        lift_motors.spin(vex::forward);
    } else if (vel_percent < 0) {
        lift_motors.spin(vex::reverse);
    }

    return true;
}