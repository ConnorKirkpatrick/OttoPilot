#include "fstream"
class Charter{
    public:
        struct Telemetry {
            double time;
            double altitude;
            double roll;
            double pitch;
            double yaw;
            double accelX;
            double accelY;
            double accelZ;
            double motorSpeeds[4];
            double pitchCommand;
            double rollCommand;
            double yawCommand;
        };
        Charter();
        ~Charter();
        bool chartTelemetry(const Telemetry& data);
        
    private:
        std::ofstream logFile;
};