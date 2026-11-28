#ifndef MOVEMENT_H
#define MOVEMENT_H

#include "shared.h"
#include "devices.h"
#include "odom.h"
#include "vector2.h"
#include "polar.h"
#include "pid.h"

namespace movement {
    // how close to be before calling it good enough for a position with moveto, measured in millimeters
    const double move_acc_threshold = 100;
    // how close to be before calling it good enough for a rotation with rotateto, measured in radians
    const double rot_acc_threshold = 0.17;

    // moves the bot towards a specified point. returns whether it spun the motors to move
    bool moveTo(const vector2& target, double dt);
    // rotates the bot towards a specified angle. returns whether it spun the motors to move
    bool rotateTo(double target, double dt);
}

#endif