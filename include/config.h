#pragma once
#include <Arduino.h>

namespace Config {
    constexpr bool REVERSE_ACCELERATE = true;
    constexpr bool REVERSE_TURN = false;

    // Driving parameters and PWM
    constexpr int   MIN_PWM = 120;
    constexpr float STEERING_SENSITIVITY = 0.8f;
    constexpr int   PWM_FREQ             = 5000;
    constexpr int   PWM_RES              = 8;

    // Left motor (Channel A)
    constexpr uint8_t PIN_ENA  = 25;
    constexpr uint8_t PIN_IN1  = 26;
    constexpr uint8_t PIN_IN2  = 27;
    constexpr uint8_t CH_LEFT  = 0;

    // Right motor (Channel B)
    constexpr uint8_t PIN_IN3  = 14;
    constexpr uint8_t PIN_IN4  = 12;
    constexpr uint8_t PIN_ENB  = 13;
    constexpr uint8_t CH_RIGHT = 1;

    // Protection against loss of signal (ms)
    constexpr unsigned long FAILSAFE_TIMEOUT = 500;

    // Servo
    constexpr uint8_t PIN_SERVO = 32;
    constexpr int SERVO_CLOSE_ANGLE = 0;
    constexpr int SERVO_OPEN_ANGLE = 90;
    constexpr unsigned long SERVO_OPEN_TIME = 5000;

    // Audio MAX98357A (I2S)
    constexpr uint8_t PIN_I2S_BCLK = 21;
    constexpr uint8_t PIN_I2S_LRC  = 22;
    constexpr uint8_t PIN_I2S_DIN  = 17;

    // SD (SPI)
    constexpr uint8_t PIN_SD_SCK   = 18;
    constexpr uint8_t PIN_SD_MISO  = 19;
    constexpr uint8_t PIN_SD_MOSI  = 23;
    constexpr uint8_t PIN_SD_CS    = 5;

}

struct ControlerData {
    int16_t steer;
    int16_t throttle;
    uint8_t servoAngle;
    bool button;
};