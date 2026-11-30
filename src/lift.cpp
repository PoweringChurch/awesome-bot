#include "lift.h"
#include <cmath>
using namespace entered_devices;

double lift::rel_max = lift::max_revs;
double lift::rel_min = 0;

void lift::recalibrate_min() {
    rel_min = lift_motor1.position(vex::rev);
    rel_max = lift::rel_min + lift::max_revs;
}

pid lift_pid = pid(10500,0,80000);
bool lift::moveTo(double percen, double dt, bool shutup) {
    double target = lift::rel_min + (percen * lift::max_revs);

    double position = lift_motor1.position(vex::rev);
    double displacement = fabs(target - position);

    // Check if target has been reached
    if ((displacement) < move_acc_threshold) {
        if (!shutup)
            printf("reached w/ a displacement of %0.3f (%0.3f - %0.3f)\n", displacement, target, position);
        lift_motors.stop(vex::brake);
        return false;
    }

    // calculate PID output
    float velocity = lift_pid.calculate(target, position, dt);

    // convert PID output to motor percentage
    double vel_percent = clamp(
        (velocity / entered_devices::max_motor_speed) * 100.0,
        -100.0,
        100.0
    );
    if (!shutup)
        printf("vel percent: %0.3f, err: %0.3f \n", vel_percent, position - target );

    lift_motors.setVelocity(vel_percent, vex::percent);
    lift_motors.spin(vex::forward);

    return true;
}