#pragma once
#include <Arduino.h>
#include <ESP32Servo.h>
#include "config.h"

class ServoMechanism {
    private:
        Servo _servo;
        bool _isActive = false;
        unsigned long _openStartTime = 0;

    public:
        void begin();
        void trigger();
        bool update();
        bool isActive() const {return _isActive;}   
};