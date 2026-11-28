#ifndef PID_H
#define PID_H

class pid {
public:
    double kp, ki, kd;
    pid() { kp = ki = kd = 1; }
    pid(double kp, double ki, double kd) : kp(kp), ki(ki), kd(kd) {}
    double prev_err, integral;
    double calculate(const double& target, const double& current, const double& dt) {
        double err = target - current;
        double p = kp*err;

        integral += err*dt;
        double i = ki * integral;

        double derivative = (err - prev_err) / dt;
        double d = kd*derivative;

        prev_err = err;
        return p + i + d;
    };
};
#endif