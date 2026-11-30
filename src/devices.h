#ifndef DEVICES_H
#define DEVICES_H

#include "vex.h"
using namespace vex;

namespace entered_devices {
    extern vex::brain mainBrain;
    extern vex::controller control;

    extern vex::motor right_motor_1;
    extern vex::motor right_motor_2;
    extern vex::motor right_motor_3;
    extern vex::motor_group right_train;

    extern vex::motor left_motor_1;
    extern vex::motor left_motor_2;
    extern vex::motor left_motor_3;
    extern vex::motor_group left_train;

    extern vex::motor lift_motor1;
    extern vex::motor lift_motor2;
    extern vex::motor_group lift_motors;


    // how much distance is travelled in one spin of the wheels
    const double wheel_travel = 260;
    // distance between left and right wheels
    const double track_width = 380;
    // distance between front and back wheels
    const double wheel_base = 216;
    // 36t : 60t gears
    const double gear_ratio = 0.6;
    const float max_motor_speed = 200.0;

}
#endif