#include <webots/Robot.hpp>
#include <webots/Motor.hpp>

#include <src/headers/Charter.hpp>
#include <src/headers/MotorController.hpp>
#include <src/headers/Sensors.hpp>
#include <src/headers/Mixer.hpp>
#include <src/headers/PID.hpp>


#include <iostream>

using namespace webots;

int main(int argc, char **argv) {
  // test to setup sensors
  webots::Robot robot;
  int timestep = robot.getBasicTimeStep();

  Charter charter;
  Sensors sensors(&robot);

  // // Sensor output for debugging
  // int count = robot.getNumberOfDevices();
  // for (int i = 0; i < count; i++) {
  //   Device* d = robot.getDeviceByIndex(i);
  //   std::cout << "Device " << i
  //             << ": " << d->getName()
  //             << " (type " << d->getNodeType() << ")"
  //             << std::endl;
  // }

  
  // Getting fixed motors from model
  Motor* frontLeft  = robot.getMotor("front left propeller");
  Motor* frontRight = robot.getMotor("front right propeller");
  Motor* rearLeft   = robot.getMotor("rear left propeller");
  Motor* rearRight  = robot.getMotor("rear right propeller");

  // Check for missing devices
  if (!frontLeft || !frontRight || !rearLeft || !rearRight) {
    std::cerr << "Error: One or more propeller motors not found." << std::endl;
    return 1;
  }

  Motor* motors[4] = {frontLeft, frontRight, rearLeft, rearRight};
  MotorController motorController(motors);
  motorController.setLimits(0, 250);

  Mixer mixer(0, 250);

  PID pidAlt(1.2, 0.0, 2.0); 
  PID pidPitch(1.2, 2.0, 0.0);
  PID pidRoll(1.5, 2.5, 0.0);
  PID pidYaw(1.2, 0.0, 0.0);
  

  double targetAlt = 2.0;
  double targetPitch = 0.0;
  double targetRoll = 0.0;
  double targetYaw = 0.0;
  double baseThrust = 75.0;
  // Main loop
  while (robot.step(timestep) != -1) {
    // Simple altitude hold
    double altThrust = pidAlt.update(targetAlt, sensors.getGPSValues()[2], timestep / 1000.0);

    // attitude holder
    double pitch = pidPitch.update(targetPitch, sensors.getGyroValues()[0], timestep / 1000.0);
    double roll = pidRoll.update(targetRoll, sensors.getGyroValues()[1], timestep / 1000.0);
    double yaw = pidYaw.update(targetYaw, sensors.getGyroValues()[2], timestep / 1000.0);

    double* motorSpeeds = mixer.mix(baseThrust+altThrust, pitch, roll, yaw);
    double new_torques[4] = {motorSpeeds[0], motorSpeeds[1], motorSpeeds[2], motorSpeeds[3]};
    motorController.setTorques(new_torques);


    // Log out data
    const double* gyroValues = sensors.getGyroValues();
    const double* torques = motorController.getTorques();
    charter.chartTelemetry({robot.getTime(), sensors.getGPSValues()[2], sensors.getGyroValues()[0], sensors.getGyroValues()[1], sensors.getGyroValues()[2], gyroValues[0], gyroValues[1], gyroValues[2], torques[0], torques[1], torques[2], torques[3], pitch, roll, yaw});
  }

  return 0;
}