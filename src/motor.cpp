#include "motor.h"

Motor::Motor(uint8_t pinIN1, uint8_t pinIN2, uint8_t pinEN, uint8_t pwmChannel)
    : _pinIN1(pinIN1), _pinIN2(pinIN2), _pinEN(pinEN), _pwmChannel(pwmChannel) {}

void Motor::begin() {
    pinMode(_pinIN1, OUTPUT);
    pinMode(_pinIN2, OUTPUT);
    digitalWrite(_pinIN1, LOW);
    digitalWrite(_pinIN2, LOW);

    #if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
        ledcAttachChannel(_pinEN, Config::PWM_FREQ, Config::PWM_RES, _pwmChannel);
    #else
        ledcSetup(_pwmChannel, Config::PWM_FREQ, Config::PWM_RES);
        ledcAttachPin(_pinEN, _pwmChannel);
    #endif

    stop();
}

void Motor::writePWM(int duty) {
    duty = constrain(duty, 0, 255);
    #if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
        ledcWrite(_pinEN, duty);
    #else
        ledcWrite(_pwmChannel, duty);
    #endif
}

void Motor::setSpeed(int speedPct) {
    int setPct = constrain(speedPct, -100, 100);

    if (setPct == 0) {
        stop();
        return;
    }

    int pwmVal = map(abs(setPct), 1, 100, Config::MIN_PWM, Config::MAX_PWM);

    if (setPct > 0) {
        digitalWrite(_pinIN1, HIGH);
        digitalWrite(_pinIN2, LOW);
    } else {
        digitalWrite(_pinIN1, LOW);
        digitalWrite(_pinIN2, HIGH);
    }

    writePWM(pwmVal);
}

void Motor::stop() {
    digitalWrite(_pinIN1, LOW);
    digitalWrite(_pinIN2, LOW);
    writePWM(0);
}