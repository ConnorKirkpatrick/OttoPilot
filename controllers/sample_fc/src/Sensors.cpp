#include "headers/Sensors.hpp"
#include <cmath>

// Simple sensor manager to deal with the basic UAV sensors
// assumed used of gyro+accelerometer, barometer, compass, GPS
Sensors::Sensors(webots::Robot* robot) {
    int timestep = robot->getBasicTimeStep();

    accel = robot->getAccelerometer("accelerometer");//
    gyro = robot->getGyro("gyro");
    imu = robot->getInertialUnit("inertial unit");
    gps = robot->getGPS("gps");
    compass = robot->getCompass("compass");
    altimeter = robot->getAltimeter("altimeter");//

    // Enable sensors if present
    // set update period to 5 ms
    if (accel) accel->enable(5);
    if (gyro) gyro->enable(5);
    if (imu) imu->enable(5);
    if (gps) gps->enable(5);
    if (compass) compass->enable(5);
    if (altimeter) altimeter->enable(5);
}

const double* Sensors::getGyroValues() {
    if (gyro) {
        return gyro->getValues();
    }
    return nullptr;
}
const double* Sensors::getAccelerometerValues() {
    if (accel) {
        return accel->getValues();
    }
    return nullptr;
}

const double* Sensors::getIMUValues() {
    if (imu) {
        return imu->getRollPitchYaw();
    }
    return nullptr;
}

const double* Sensors::getGPSValues() {
    if (gps) {
        return gps->getValues();
    }
    return nullptr;
}

const double* Sensors::getCompassValues() {
    if (compass) {
        return compass->getValues();
    }
    return nullptr;
}

