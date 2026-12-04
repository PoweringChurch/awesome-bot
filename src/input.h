#ifndef INPUT_H
#define INPUT_H

namespace input {
    const int deadband = 5;
    extern bool awaiting_recal_input;
    void process_buttons(double dt);
    void process_axes(double dt);
}
#endif