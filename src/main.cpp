// 70649F Golden Hand Maidens
#include "vex.h"
#include "vector2.h"
#include "behavior.h"
#include "devices.h"
#include "odom.h"
#include "movement.h"
#include "input.h"
#include "display.h"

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

void usercontrol(void) {
  while (1) {
    switch (active_mode)
    {
      case (MATCH_LOAD): matchload::process(input::processms); break;
      case (DRIVER_CONTROL): input::process_axes(input::processms); break;
      default: break;
    }
    input::process_buttons(input::processms);
    wait(input::processms, msec);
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