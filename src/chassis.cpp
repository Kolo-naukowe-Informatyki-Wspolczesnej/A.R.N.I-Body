#include "chassis.h"

Chassis::Chassis()
    : _leftMotor(Config::PIN_IN1, Config::PIN_IN2, Config::PIN_ENA, Config::CH_LEFT),
      _rightMotor(Config::PIN_IN3, Config::PIN_IN4, Config::PIN_ENB, Config::CH_RIGHT) {}

void Chassis::begin() {
    _leftMotor.begin();
    _rightMotor.begin();
}

void Chassis::drive(int throttle, int steer) {
    int accelerate = Config::REVERSE_ACCELERATE ? -throttle : throttle;
    int turn = Config::REVERSE_TURN ? -steer : steer;

    int leftWheel  = 0;
    int rightWheel = 0;

    if (abs(accelerate) < 10) {
        leftWheel  = turn;
        rightWheel = -turn;
    } else {
        int turnCorrection = turn * Config::STEERING_SENSITIVITY;

        if (accelerate > 0) {
            leftWheel  = accelerate + turnCorrection;
            rightWheel = accelerate - turnCorrection;
        } else {
            leftWheel  = accelerate - turnCorrection;
            rightWheel = accelerate + turnCorrection;
        }

        int maxVal = max(abs(leftWheel), abs(rightWheel));
        if (maxVal > 100) {
            leftWheel  = (leftWheel * 100) / maxVal;
            rightWheel = (rightWheel * 100) / maxVal;
        }
    }

    _lastLeftSpeed  = leftWheel;
    _lastRightSpeed = rightWheel;

    _leftMotor.setSpeed(leftWheel);
    _rightMotor.setSpeed(rightWheel);
}

void Chassis::stop() {
    _lastLeftSpeed  = 0;
    _lastRightSpeed = 0;
    _leftMotor.stop();
    _rightMotor.stop();
}