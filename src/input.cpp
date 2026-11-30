#include "input.h"

using namespace entered_devices;

bool input::awaiting_recal_input = false;

bool stop_train_left = true;
bool stop_train_right = true;

/*  A - Cycle
    X - Special for mode
        > Matchloading toggles awaiting piece
    Directions - recalibrate for respective directions based on input
        > When not awaiting recal input, Left switches screens
    Y - Enter recalibration mode
        > If awaiting recal input, sets the current position as the new min for the 
*/ 
void input::process_buttons(double dt)
{
    if (awaiting_recal_input) {
        const double half_base = wheel_base / 2;
        if (control.ButtonRight.PRESSED) {
            odom::recalibrate_x(behavior::field_constants::fieldSize.x - half_base, 0);
        }
        if (control.ButtonUp.PRESSED) {
            odom::recalibrate_y(half_base, M_PI_2);
        }
        if (control.ButtonLeft.PRESSED) {
            odom::recalibrate_x(half_base, M_PI);
        }
        if (control.ButtonDown.PRESSED) {
            odom::recalibrate_y(behavior::field_constants::fieldSize.y - half_base, M_3PI_4);
        }
        if (control.ButtonB.PRESSED) {
            lift::recalibrate_min();
        }
        if (control.ButtonY.PRESSED) {
            awaiting_recal_input = false;
        }
        return;
    }
    if (control.ButtonA.PRESSED) { 
        behavior::cycle_mode(); 
    }
    if (control.ButtonX.PRESSED) {
        if (behavior::active_mode == behavior::MATCH_LOAD) {
            behavior::matchload::awaiting_piece = !behavior::matchload::awaiting_piece;
        }
    }
    if (control.ButtonLeft.PRESSED) {
        display::current_screen = (display::current_screen % 2) + 1;
    }
    // enter recal
    if (control.ButtonY.PRESSED) {
        awaiting_recal_input = true;
    }
    // lift controls
    if (control.ButtonR1.pressing()) {
        lift::moveTo(1.0, dt, false);
    } else if (control.ButtonR2.pressing()) {
        lift::moveTo(0.0, dt, false);
    } else {
        lift::moveTo(lift_motor1.position(vex::rev) / lift::rel_max, dt, true);
    }
}
void input::process_axes(double dt) {
    int trainLeftSpeed = control.Axis3.position() - control.Axis1.position();
    int trainRightSpeed = -control.Axis3.position() - control.Axis1.position();

    if (trainLeftSpeed < deadband && trainLeftSpeed > -deadband) {
        if (stop_train_left)
        {
        left_train.stop();
        stop_train_left = false;
        } else {
        stop_train_left = true;
        }
    }
    if (trainRightSpeed < deadband && trainRightSpeed > -deadband) {
        if (stop_train_right) {
        right_train.stop();
        stop_train_right = false;
        } else {
        stop_train_right = true;
        }
    }
    
    left_train.setVelocity(trainLeftSpeed, percent);
    left_train.spin(forward);
    right_train.setVelocity(trainRightSpeed, percent);
    right_train.spin(forward);
}