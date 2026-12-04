#include "odom.h"
using namespace entered_devices;

namespace odom {
  polar delta = polar(0,0);
  vector2 position = entered_devices::start_position;
  vector2 confidence = vector2(0,0);
  double heading = 0;

  double prev_left = 1;
  double prev_right = 1;
}

void odom::initialize_odom() {
    position = vector2(0,0);
    prev_left =
        (left_motor_1.position(rev) +
         left_motor_2.position(rev) +
         left_motor_3.position(rev)) / 3.0;

    prev_right =
        (right_motor_1.position(rev) +
         right_motor_2.position(rev) +
         right_motor_3.position(rev)) / 3.0;

    delta = polar(0, 0);
}

void odom::recalibrate_x(double x, double h) {
  position.x = x;
  confidence.x = 1;
  heading = polar::normalize_angle(h);
  initialize_odom();
}
void odom::recalibrate_y(double y, double h) {
  position.y = y;
  confidence.y = 1;
  heading = polar::normalize_angle(h);
  initialize_odom();
}
void odom::update_odom() {
  float left = (left_motor_1.position(rev)+left_motor_2.position(rev)+left_motor_3.position(rev)) / 3;
  float right = (right_motor_1.position(rev)+right_motor_2.position(rev)+right_motor_3.position(rev)) / 3;
  
  double dL = (left - prev_left) * wheel_travel * gear_ratio;
  double dR = (right - prev_right) * wheel_travel * gear_ratio;
  prev_left = left;
  prev_right = right;
  double magnitude = (dL + dR) / 2.0;
  double theta = (dR - dL) / track_width;
  delta.r = magnitude;
  delta.theta = theta;

  position.x += magnitude * cos(heading + (theta / 2.0));
  position.y += magnitude * sin(heading + (theta / 2.0));
  position.x = clamp(position.x, 0, behavior::field_constants::fieldSize.x);
  position.y = clamp(position.y, 0, behavior::field_constants::fieldSize.y);
  heading = polar::normalize_angle(heading + theta);
}
void odom::calculate_confidence() {
    float left_v1 = left_motor_1.velocity(percent);
    float left_v2 = left_motor_2.velocity(percent);
    float left_v3 = left_motor_3.velocity(percent);
    
    float right_v1 = right_motor_1.velocity(percent);
    float right_v2 = right_motor_2.velocity(percent);
    float right_v3 = right_motor_3.velocity(percent);

    float left_variance = (fabs(left_v1 - left_v2) + fabs(left_v2 - left_v3) + fabs(left_v1 - left_v3)) / 3.0;
    float right_variance = (fabs(right_v1 - right_v2) + fabs(right_v2 - right_v3) + fabs(right_v1 - right_v3)) / 3.0;

    float avg_torque = (left_motor_1.torque(Nm) + right_motor_1.torque(Nm)) / 2.0;
    float avg_velocity = (left_v1 + right_v1) / 2.0;
    
    bool is_stalled = (avg_torque > 1.05 && fabs(avg_velocity) < 5.0);

    double variance_penalty = clamp((left_variance + right_variance) / 30.0, 0.0, 0.8);
    double stall_penalty = is_stalled ? 0.7 : 0.0;
    double long_travel_penalty = delta.r / 1000;
    double lat_travel_penalty = delta.r / 800;
    confidence.x = clamp(1.0 - variance_penalty - stall_penalty - long_travel_penalty, 0.1, 1.0);
    confidence.y = clamp(confidence.y - lat_travel_penalty, 0.05, 1);
}
