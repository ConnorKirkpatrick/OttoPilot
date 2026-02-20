#include "headers/MotorController.hpp"

#include <iostream>
MotorController::MotorController(webots::Motor *motors[4]) {
    motorFL = motors[0];
    motorFR = motors[1];
    motorRL = motors[2];
    motorRR = motors[3];

    setupMotor(motorFL);
    setupMotor(motorFR);
    setupMotor(motorRL);
    setupMotor(motorRR);
}

bool MotorController::setLimits(double minVel, double maxVel) {
    if (minVel >= maxVel)
        return false;
    minVelocity = minVel;
    maxVelocity = maxVel;
    return true;
}

void MotorController::setTorques(double newTorques[4]) {
    torques[0] = clamp(newTorques[0]);
    torques[1] = clamp(newTorques[1]);
    torques[2] = clamp(newTorques[2]);
    torques[3] = clamp(newTorques[3]);
    applyTorques();
}

const double* MotorController::getTorques() const {
    return torques;
}

double MotorController::clamp(double value) {
    if (value < minVelocity)
        return minVelocity;
    if (value > maxVelocity)
        return maxVelocity;
    return value;
}

void MotorController::setupMotor(webots::Motor *motor) {
    motor->setPosition(INFINITY); // Set motor to velocity control mode
    motor->setVelocity(0.0);      // Initialize velocity to zero
}

void MotorController::applyTorques() {
    motorFL->setVelocity(torques[0]);
    motorFR->setVelocity(-torques[1]);
    motorRL->setVelocity(-torques[2]);
    motorRR->setVelocity(torques[3]);  
}