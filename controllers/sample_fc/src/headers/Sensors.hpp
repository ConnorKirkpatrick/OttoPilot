#include <webots/Accelerometer.hpp>
#include <webots/Gyro.hpp>
#include <webots/InertialUnit.hpp>
#include <webots/GPS.hpp>
#include <webots/Compass.hpp>
#include <webots/Altimeter.hpp>
#include <webots/Robot.hpp>

class Sensors{
    public:
        Sensors(webots::Robot* robot);
        ~Sensors() = default;

        const double* getGyroValues();
        const double* getAccelerometerValues();
        const double* getIMUValues();
        const double* getGPSValues();
        const double* getCompassValues();

    private:
        webots::Accelerometer* accel;
        webots::Gyro* gyro;
        webots::InertialUnit* imu;
        webots::GPS* gps;
        webots::Compass* compass;
        webots::Altimeter* altimeter;
};