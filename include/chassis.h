#pragma once
#include <Arduino.h>
#include "config.h"
#include "motor.h"

class Chassis {
private:
    Motor _leftMotor;
    Motor _rightMotor;
    int _lastLeftSpeed = 0;
    int _lastRightSpeed = 0;
    int applyRamp(int current, int target) const;

public:
    Chassis();
    void begin();
    void drive(int throttle, int steer);
    void stop();
    int getLeftSpeed() const { return _lastLeftSpeed; }
    int getRightSpeed() const { return _lastRightSpeed; }
};