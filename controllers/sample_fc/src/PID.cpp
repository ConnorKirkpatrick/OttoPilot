#include "headers/PID.hpp"

PID::PID(double kp, double ki, double kd) {
    params.kp = kp;
    params.ki = ki;
    params.kd = kd;
}

double PID::update(double setpoint, double measured, double dt) {
    double error = setpoint - measured;

    // Proportional term
    double Pout = params.kp * error;

    // Integral term
    params.integral += error * dt;
    // clamp integral within the set limits
    if (params.integral > params.integralLimit) {
        params.integral = params.integralLimit;
    } else if (params.integral < -params.integralLimit) {
        params.integral = -params.integralLimit;
    }
    double Iout = params.ki * params.integral;

    // Derivative term
    double derivative = (error - params.previousError) / dt;
    // filter derivitive value using past value
    double filtered_derivative = params.derivative_filter * derivative + (1.0 - params.derivative_filter) * params.previousDerivative;

    params.previousDerivative = filtered_derivative;
    double Dout = params.kd * filtered_derivative;

    // update stored error and output
    params.previousError = error;
    double output = Pout + Iout + Dout;
    return output;
}