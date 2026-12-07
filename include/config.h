#pragma once
#include <Arduino.h>

namespace Config {
    constexpr bool REVERSE_ACCELERATE = true;
    constexpr bool REVERSE_TURN = false;

    // Driving parameters and PWM
    constexpr uint8_t MIN_PWM = 150;
    constexpr uint8_t MAX_PWM = 255;
    constexpr float STEERING_SENSITIVITY = 0.8f;
    constexpr uint16_t PWM_FREQ = 5000;
    constexpr uint8_t PWM_RES = 8;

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

    // Servo
    constexpr uint8_t PIN_SERVO = 32;
    constexpr uint8_t SERVO_CLOSE_ANGLE = 90;
    constexpr uint8_t SERVO_OPEN_ANGLE = 0;
    constexpr uint8_t SERVO_PERIOD_HZ = 50;
    constexpr uint16_t SERVO_MIN_US = 500;
    constexpr uint16_t SERVO_MAX_US = 2400;

    // Audio MAX98357A (I2S)
    constexpr uint8_t PIN_I2S_BCLK = 21;
    constexpr uint8_t PIN_I2S_LRC  = 22;
    constexpr uint8_t PIN_I2S_DIN  = 17;
    constexpr float AUDIO_GAIN = 0.5f;
    constexpr const char* AUDIO_FILE = "/song.mp3"; // remember to add '/'
    
    // SD (SPI)
    constexpr uint8_t PIN_SD_SCK   = 18;
    constexpr uint8_t PIN_SD_MISO  = 19;
    constexpr uint8_t PIN_SD_MOSI  = 23;
    constexpr uint8_t PIN_SD_CS    = 5;

    // Timings 
    constexpr unsigned long FAILSAFE_TIMEOUT = 500;
    constexpr unsigned long LOOP_INTERVAL_MS = 20;
    constexpr unsigned long SERVO_OPEN_TIME = 5000;
    constexpr uint8_t SERVO_PWM_TIMER   = 2;

}

struct ControlerData {
    int16_t steer;
    int16_t throttle;
    bool button;
};