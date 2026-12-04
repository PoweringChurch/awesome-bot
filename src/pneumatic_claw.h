#ifndef CLAW_H
#define CLAW_H

namespace claw {
  const int airflow_durationms = 100;
  enum command {none, open, close};
  void process_queue_command();
  void process_queue_desired();
  void request_open();
  void request_close();
  void request_toggle();
  void reset_claw();
}
#endif