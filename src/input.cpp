#include "input.h"
#include "devices.h"
#include "behavior.h"
#include "display.h"
#include "odom.h"
#include "lift.h"
#include "pneumatic_claw.h"

using namespace entered_devices;
/*  A - Cycle
    X - Special for mode
        > Matchloading toggles awaiting piece
    Directions - recalibrate for respective directions based on input
        > When not awaiting recal input, Left switches screens
    Y - Enter recalibration mode
*/
bool stop_train_left = true;
bool stop_train_right = true;
bool input::awaiting_recal_input = false;
void input::process_buttons(double dt)
{
  if (awaiting_recal_input)
  {
    const double half_base = wheel_base / 2;
    if (control.ButtonRight.PRESSED) {
      odom::recalibrate_x(behavior::field_constants::fieldSize.x - half_base, 0);
      awaiting_recal_input = false;
    }
    if (control.ButtonUp.PRESSED) {
      odom::recalibrate_y(half_base, M_PI_2);
      awaiting_recal_input = false;
    }
    if (control.ButtonLeft.PRESSED) {
      odom::recalibrate_x(half_base, M_PI);
      awaiting_recal_input = false;
    }
    if (control.ButtonDown.PRESSED) {
      odom::recalibrate_y(behavior::field_constants::fieldSize.y - half_base, M_3PI_4);
      awaiting_recal_input = false;
    }
    if (control.ButtonY.PRESSED)
      awaiting_recal_input = false;
    return;
  }

  if (control.ButtonA.PRESSED)
    behavior::cycle_mode();
  if (control.ButtonB.PRESSED)
    claw::request_toggle();
  if (control.ButtonX.PRESSED)
  {
    if (behavior::active_mode == behavior::MATCH_LOAD)
      behavior::matchload::awaiting_piece = !behavior::matchload::awaiting_piece;
  }
  if (control.ButtonLeft.PRESSED)
    display::current_screen = (display::current_screen % 2) + 1;
  // enter recal
  if (control.ButtonY.PRESSED)
    awaiting_recal_input = true;
  // lift controls
  if (control.ButtonR1.pressing())
    lift::moveTo(1.0, dt, false);
  else if (control.ButtonR2.pressing())
    lift::moveTo(0.0, dt, false);
  else
    lift::moveTo(lift_motor1.position(vex::rev) / lift::rel_max, dt, true);
}

const double Lfriction_compensation = 0; // 0-1
const double Rfriction_compensation = 0; // 0-1
void input::process_axes(double _)
{
  int trainLeftSpeed = control.Axis3.position() - control.Axis1.position();
  int trainRightSpeed = -control.Axis3.position() - control.Axis1.position();
  trainLeftSpeed *= (1.0 - Rfriction_compensation);
  trainRightSpeed *= (1.0 - Lfriction_compensation);
  if (trainLeftSpeed < deadband && trainLeftSpeed > -deadband) {
    left_train.stop();
  } else {
    left_train.setVelocity(trainLeftSpeed, percent);
    left_train.spin(forward);
  }
  if (trainRightSpeed < deadband && trainRightSpeed > -deadband) {
    right_train.stop();
  } else {
    right_train.setVelocity(trainRightSpeed, percent);
    right_train.spin(forward);
  }
}