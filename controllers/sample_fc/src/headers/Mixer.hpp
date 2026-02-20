class Mixer{
    public:
        Mixer(double lowerLimit, double upperLimit);
        double* mix(double thrust, double pitch, double roll, double yaw);
    private:
        double clamp(double value);
        double upperLimit;
        double lowerLimit;
};