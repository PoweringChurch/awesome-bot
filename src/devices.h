#ifndef DEVICES_H
#define DEVICES_H

#include "vex.h"
#include "vector2.h"
#include "behavior.h"

using namespace vex;

namespace entered_devices
{
  extern brain mainBrain;
  extern controller control;
  extern pneumatics piston_front;
  extern pneumatics piston_end;
  extern motor55 claw_motor;

  extern motor right_motor_1;
  extern motor right_motor_2;
  extern motor right_motor_3;
  extern motor_group right_train;

  extern motor left_motor_1;
  extern motor left_motor_2;
  extern motor left_motor_3;
  extern motor_group left_train;

  extern motor lift_motor1;
  extern motor lift_motor2;
  extern motor_group lift_motors;

  const vector2 start_position = behavior::field_constants::redMatchloader1;
  // how much distance is travelled in one spin of the wheels
  const double wheel_travel = 260;
  // distance between left and right wheels
  const double track_width = 380;
  // distance between front and back wheels
  const double wheel_base = 216;
  // 36t : 60t gears
  const double gear_ratio = 0.6;
  const float max_motor_speed = 5500;

}
#endif