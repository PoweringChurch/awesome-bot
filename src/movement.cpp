#include "movement.h"

using namespace entered_devices;
using namespace vex;

pid linear_pid = pid(1,1,1);
pid angular_pid = pid(1,1,1);
bool movement::moveTo(const vector2& target, double dt) {
  polar target_polar = polar::toPolar(target);
  polar position_polar = polar::toPolar(odom::position);
  polar displacement = polar::toPolar(target - odom::position);

  float angleError = polar::normalize_angle(displacement.theta - odom::heading);

  if ( displacement.r < move_acc_threshold / odom::confidence.x ) {
    return false;
  }

  float linearVelocity = linear_pid.calculate(target_polar.r, position_polar.r, dt);
  float angularVelocity = angular_pid.calculate(target_polar.theta, position_polar.theta, dt);

  // reduce forward velocity when not facing target
  linearVelocity *= fmax(0.0, cos(angleError));

  // differential drive movement
  float leftVel = linearVelocity - angularVelocity * track_width / 2.0;
  float rightVel = linearVelocity + angularVelocity * track_width / 2.0;

  int leftPercent = (int)clamp(
      (leftVel / entered_devices::max_motor_speed) * 100.0,
      -100, 100
  );

  int rightPercent = (int)clamp(
      (rightVel / entered_devices::max_motor_speed) * 100.0,
      -100, 100
  );
  left_train.setVelocity(leftPercent, vex::percent);
  right_train.setVelocity(rightPercent, vex::percent);

  left_train.spin(vex::forward);
  right_train.spin(vex::forward);

  return true;
}

// rotates to the bot to a specified angle. returns whether it spun the motors to rotate
bool movement::rotateTo(double target, double dt) {
  float angleError = polar::normalize_angle(target - odom::heading);;
  // if angle is within pi/36 (5 deg)
  if (angleError < movement::rot_acc_threshold / odom::confidence.y) {
    return false;
  }
  // calculate velocities
  float angularVelocity = angular_pid.calculate(target, odom::heading, dt);
  double leftVel = -angularVelocity * track_width / 2.0;
  double rightVel = angularVelocity * track_width / 2.0;

  // convert vel to percent
  const float maxPodSpeed = 360.0;
  int leftPercent = (int)clamp(
      (leftVel / maxPodSpeed) * 100.0,
      -100, 100
  );
  int rightPercent = (int)clamp(
      (rightVel / maxPodSpeed) * 100.0,
      -100, 100
  );

  left_train.setVelocity(leftPercent, vex::percent);
  right_train.setVelocity(rightPercent, vex::percent);

  left_train.spin(vex::forward);
  right_train.spin(vex::forward);

  return true;
}