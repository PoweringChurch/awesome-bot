#include "pneumatic_claw.h"
#include "vex.h"
#include "devices.h"

namespace claw
{
  const int capacity = 8;
  command command_queue[capacity];
  int head = 0;
  int tail = 0;
  int count = 0;

  bool is_open = false;
  bool executing_command = false;

  void open_claw() {
    entered_devices::piston_end.open();
    entered_devices::piston_front.close();
    executing_command = true;
    this_thread::sleep_for(airflow_durationms);
    entered_devices::piston_end.close();
    executing_command = false;
  };

  void close_claw() {
    entered_devices::piston_front.open();
    entered_devices::piston_end.close();
    executing_command = true;
    this_thread::sleep_for(airflow_durationms);
    entered_devices::piston_front.close();
    executing_command = false;
  };

  void request_open() {
    if (count >= capacity)
      return;
    command_queue[head] = command::open;
    head = (head + 1) % capacity;
    count++;
  }
  void request_close() {
    command_queue[head] = command::close;
    head = (head + 1) % capacity;
    count++;
  }
  void request_toggle() {
    if (is_open) {
      request_close();
    } else {
      request_open();
    }
  }
  // fifo
  void process_queue_command() {
    if (count == 0 || executing_command)
      return;
    command c = command_queue[tail];
    tail = (tail + 1) % capacity;
    count--;
    if (c == command::open) {
      is_open = true;
      open_claw();
    } else if (c == command::close) {
      is_open = false;
      close_claw();
    }
  }
  // lifo
  void process_queue_desired()
  {
    if (count == 0 || executing_command)
      return;
    head = (head - 1 + capacity) % capacity;
    command c = command_queue[head];
    count--;
    if (c == command::open) {
      open_claw();
      is_open = true;
    } else if (c == command::close) {
      close_claw();
      is_open = false;
    }
  }
  void reset_claw()
  {
    entered_devices::piston_front.close();
    entered_devices::piston_end.close();
    count = head = tail = 0;
  }
}