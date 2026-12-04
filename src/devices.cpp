#include "devices.h"
#include "vex.h"
using namespace vex;

namespace entered_devices
{
  brain mainBrain = brain();
  controller control = controller(primary);

  pneumatics piston_front = pneumatics(mainBrain.ThreeWirePort.A);
  pneumatics piston_end = pneumatics(mainBrain.ThreeWirePort.B);
  motor55 claw_motor = motor55(PORT7, false);

  motor right_motor_1 = motor(PORT1, ratio6_1, false);
  motor right_motor_2 = motor(PORT2, ratio6_1, false);
  motor right_motor_3 = motor(PORT3, ratio6_1, false);

  motor left_motor_1 = motor(PORT4, ratio6_1, false);
  motor left_motor_2 = motor(PORT5, ratio6_1, false);
  motor left_motor_3 = motor(PORT6, ratio6_1, false);

  motor lift_motor1 = motor(PORT11, ratio18_1, true);
  motor lift_motor2 = motor(PORT12, ratio18_1, false);

  motor_group right_train = motor_group(right_motor_1, right_motor_2, right_motor_3);
  motor_group left_train = motor_group(left_motor_1, left_motor_2, left_motor_3);
  motor_group lift_motors = motor_group(lift_motor1, lift_motor2);

}