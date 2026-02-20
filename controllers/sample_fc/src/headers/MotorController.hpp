#include <webots/Motor.hpp>
#include <webots/Robot.hpp>

class MotorController {
    public:
        MotorController(webots::Motor *motors[4]);
        bool setLimits(double minVelocity, double maxVelocity);
        void setTorques(double torques[4]);
        const double* getTorques() const;
    private:
        webots::Motor* motorFL;
        webots::Motor* motorFR;
        webots::Motor* motorRL;
        webots::Motor* motorRR;
        
        // Control outputs
        double torques[4];
        // Control limits
        double minVelocity = 0.0;
        double maxVelocity = 250.0;
        
        double clamp(double value);
        void setupMotor(webots::Motor *motor);
        void applyTorques();
};