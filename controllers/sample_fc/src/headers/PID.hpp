class PID{
    public:
        struct pid_params{
            double kp;
            double ki;
            double kd;
            double integral = 0.0;
            double previousError = 0.0;
            double integralLimit = 2.0;
            double previousDerivative = 0.0;
            double derivative_filter = 0.1;
        };
        PID(double kp, double ki, double kd);
        double update(double setpoint, double measured, double dt);
    private:
        pid_params params;
};