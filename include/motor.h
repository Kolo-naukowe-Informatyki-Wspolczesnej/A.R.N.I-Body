#pragma once
#include <Arduino.h>
#include "config.h"

class Motor {
    private:
        uint8_t _pinIN1, _pinIN2, _pinEN, _pwmChannel;
        void writePWM(int duty);

    public:
        Motor(uint8_t pinIN1, uint8_t pinIN2, uint8_t pinEN, uint8_t pwmChannel);
        void begin();
        void setSpeed(int speedPct);
        void stop();
};