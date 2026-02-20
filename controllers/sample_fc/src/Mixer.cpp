#include "headers/Mixer.hpp"

Mixer::Mixer(double lowerLimit, double upperLimit) {
    this->upperLimit = upperLimit;
    this->lowerLimit = lowerLimit;
}

double* Mixer::mix(double thrust, double pitch, double roll, double yaw) {
    // outputs in FL, FR, RL, RR order
    static double outputs[4];
    outputs[0] = clamp(thrust + pitch + roll - yaw);
    outputs[1] = clamp(thrust + pitch - roll + yaw); 
    outputs[2] = clamp(thrust - pitch + roll + yaw); 
    outputs[3] = clamp(thrust - pitch - roll - yaw);  
    return outputs;
}

double Mixer::clamp(double value) {
    if (value > upperLimit) {
        return upperLimit;
    } else if (value < lowerLimit) {
        return lowerLimit;
    }
    return value;
}