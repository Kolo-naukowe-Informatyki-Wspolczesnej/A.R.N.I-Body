#include "chassis.h"

Chassis::Chassis()
    : _leftMotor(Config::PIN_IN1, Config::PIN_IN2, Config::PIN_ENA, Config::CH_LEFT),
      _rightMotor(Config::PIN_IN3, Config::PIN_IN4, Config::PIN_ENB, Config::CH_RIGHT) {}

void Chassis::begin() {
    _leftMotor.begin();
    _rightMotor.begin();
}

int Chassis::applyRamp(int current, int target) const {
    if ((current > 0 && target < 0) || (current < 0 && target > 0)) {
        if (current > 0) return max(current - Config::BRAKE_STEP, 0);
        return min(current + Config::BRAKE_STEP, 0);
    }

    if (target > current) return min(current + Config::ACCEL_STEP, target);

    if (target < current) return min(current - Config::ACCEL_STEP, target);

    return current;
}


void Chassis::drive(int throttle, int steer) {
    int accelerate = Config::REVERSE_ACCELERATE ? -throttle : throttle;
    int turn = Config::REVERSE_TURN ? -steer : steer;

    int targetLeft  = 0;
    int targetRight = 0;

    if (abs(accelerate) < 10) {
        targetLeft  = turn;
        targetRight = -turn;
    } else {
        int turnCorrection = turn * Config::STEERING_SENSITIVITY;

        if (accelerate > 0) {
            targetLeft  = accelerate + turnCorrection;
            targetRight = accelerate - turnCorrection;
        } else {
            targetLeft  = accelerate - turnCorrection;
            targetRight = accelerate + turnCorrection;
        }

        int maxVal = max(abs(targetLeft), abs(targetRight));
        if (maxVal > 100) {
            targetLeft  = (targetLeft * 100) / maxVal;
            targetRight = (targetRight * 100) / maxVal;
        }
    }
    _lastLeftSpeed = applyRamp(_lastLeftSpeed, targetLeft);
    _lastRightSpeed = applyRamp(_lastRightSpeed, targetRight);

    _leftMotor.setSpeed(_lastLeftSpeed);
    _rightMotor.setSpeed(_lastRightSpeed);
}

void Chassis::stop() {
    _lastLeftSpeed  = 0;
    _lastRightSpeed = 0;
    _leftMotor.stop();
    _rightMotor.stop();
}