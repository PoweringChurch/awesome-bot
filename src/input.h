#ifndef INPUT_H
#define INPUT_H

#include "devices.h"
#include "behavior.h"
#include "display.h"
#include "odom.h"
#include "lift.h"

namespace input {
    const int processms = 20;
    const int deadband = 5;

    extern bool awaiting_recal_input;
    void process_buttons(double dt);
    void process_axes(double dt);
}
#endif