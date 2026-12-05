#include "servo_mechanism.h"

void ServoMechanism::begin() {
    ESP32PWM::allocateTimer(Config::SERVO_PWM_TIMER);
    _servo.setPeriodHertz(Config::SERVO_PERIOD_HZ);
    _servo.attach(Config::PIN_SERVO, Config::SERVO_MIN_US, Config::SERVO_MAX_US);
    _servo.write(Config::SERVO_CLOSE_ANGLE);
}

void ServoMechanism::trigger() {
    if (_isActive) return;

    _servo.write(Config::SERVO_OPEN_ANGLE);
    _isActive = true;
    _openStartTime = millis();
}

bool ServoMechanism::update() {
    if (!_isActive) return false;

    if (millis() - _openStartTime >= Config::SERVO_OPEN_TIME) {
        _servo.write(Config::SERVO_CLOSE_ANGLE);
        _isActive = false;
        return true;
    }
    
    return false;
}
