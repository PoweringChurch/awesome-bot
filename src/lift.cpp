#include "lift.h"

using namespace devices;

void lift::recalibrate_min() {
    rel_min == lift_motor1.position(rev);
    rel_max = lift::rel_min + lift::max_revs;
}

pid lift_pid = pid(1,1,1);
bool lift::moveTo(double percen, double dt) {
    double target = lift::rel_min + (percen*lift::max_revs);
    double displacement = target - lift_motor1.position(rev);
    if ( displacement < move_acc_threshold) {
        return false;
    }
    float velocity = lift_pid.calculate(target, lift_motor1.position(rev), dt);
    int vel_percent = (int)clamp(
        (velocity / devices::max_motor_speed) * 100.0,
        -100, 100
    );
    lift_motors.setVelocity(vel_percent, percent);
    lift_motors.spin(forward);
    return true;
}