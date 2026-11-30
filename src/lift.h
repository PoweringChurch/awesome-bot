#ifndef LIFT_H
#define LIFT_H

#include "devices.h"
#include "shared.h"
#include "pid.h"

namespace lift {
    const float move_acc_threshold = 0;
    const float max_revs = 3.5; // currently completely arbitrary
    extern double rel_max;
    extern double rel_min;
    void recalibrate_min();
    // moves the lift to a specified height, passed as a percentage of the max height. returns whether it spun the motors to move
    bool moveTo(double percent, double dt, bool shutup);
    bool move(bool up, double dt);
}
#endif