#include "headers/Charter.hpp"
#include <chrono>
#include <string>
Charter::Charter() {
    // Constructor implementation (if needed)
    std::string folder = "Visualise/"; // Ensure this folder exists in your working directory
    std::string filename = folder + "telemetry.csv"; //+ std::to_string(std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count()) + ".csv";
    logFile.open(filename);
    logFile << "time,altitude,pitch,roll,yaw,accelX,accelY,accelZ,motor_FL,motor_FR,motor_RL,motor_RR,pitchCommand,rollCommand,yawCommand\n";  // header row
}

Charter::~Charter() {
    // Destructor implementation (if needed)
    logFile.close();
}

bool Charter::chartTelemetry(const Telemetry& data) {
    if (logFile.is_open()) {
        logFile << data.time << ","
                << data.altitude << ","
                << data.pitch << ","
                << data.roll << ","
                << data.yaw << ","
                << data.accelX << ","
                << data.accelY << ","
                << data.accelZ << ","
                << data.motorSpeeds[0] << ","
                << data.motorSpeeds[1] << ","
                << data.motorSpeeds[2] << ","
                << data.motorSpeeds[3] << ","
                << data.pitchCommand << ","
                << data.rollCommand << ","
                << data.yawCommand << "\n";
        return true;
    }
    return false;
}