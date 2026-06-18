#pragma once

class Retracter
{
    private:
        const int* pistonPins;
        const int* reversePins;
        int numPistonCount;

    public:
       void insert(int port);
       void retract(int port);
       void retractAllExcept(int port);
       void resetCylinders();
       Retracter(const int* pistonPins, int count);
};
