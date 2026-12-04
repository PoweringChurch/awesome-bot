// 70649F Golden Hand Maidens
#include "vex.h"
#include "behavior.h"
#include "devices.h"
#include "odom.h"
#include "movement.h"
#include "input.h"
#include "display.h"
#include "pneumatic_claw.h"
#include "lift.h"

using namespace vex;
using namespace behavior;
using namespace entered_devices;

competition comp;

void pre_auton() {
  odom::recalibrate_x(0, 0);
  odom::recalibrate_y(0, 0);
  odom::initialize_odom();
  lift::recalibrate_min();
  set_mode(DRIVER_CONTROL);
}
void autonomous(void) {
}
const int processms = 20;
void usercontrol(void) {
  while (1) {
    switch (active_mode)
    {
      case (MATCH_LOAD): matchload::process(processms); break;
      default: break;
    }
    input::process_axes(processms);
    input::process_buttons(processms);
    claw::process_queue_command();
    wait(processms, msec);
    odom::update_odom();
    odom::calculate_confidence();
  }
}
int main() {
  // this doesnt print at all vv
  comp.autonomous(autonomous);
  comp.drivercontrol(usercontrol);
  pre_auton();
  while (true) {
    wait(250, msec);
    display::draw_screen();
  }
}