#pragma once
#include <Arduino.h>

namespace Config {
    constexpr bool REVERSE_ACCELERATE = true;
    constexpr bool REVERSE_TURN = false;

    // Driving parameters and PWM
    constexpr uint8_t MIN_PWM = 90;
    constexpr uint8_t MAX_PWM = 200; 
    constexpr float STEERING_SENSITIVITY = 0.8f;
    constexpr uint16_t PWM_FREQ = 1000;
    constexpr uint8_t PWM_RES = 8;
    constexpr uint8_t ACCEL_STEP = 5;
    constexpr uint8_t BRAKE_STEP = 10;

    // Left motor (Channel A)
    constexpr uint8_t PIN_ENA  = 32;
    constexpr uint8_t PIN_IN1  = 33;
    constexpr uint8_t PIN_IN2  = 25;
    constexpr uint8_t CH_LEFT  = 4;  

    // Right motor (Channel B)
    constexpr uint8_t PIN_IN3  = 26;
    constexpr uint8_t PIN_IN4  = 27; 
    constexpr uint8_t PIN_ENB  = 13;
    constexpr uint8_t CH_RIGHT = 5;  

    // Servo
    constexpr uint8_t PIN_SERVO = 15;
    constexpr uint8_t SERVO_CLOSE_ANGLE = 90;   
    constexpr uint8_t SERVO_OPEN_ANGLE  = 0;  
    constexpr uint8_t SERVO_PERIOD_HZ = 50;
    constexpr uint16_t SERVO_MIN_US = 500;
    constexpr uint16_t SERVO_MAX_US = 2400;

    // SD card
    constexpr uint8_t PIN_SD_CS    = 5;
    constexpr uint8_t PIN_SD_MOSI  = 23;
    constexpr uint8_t PIN_SD_MISO  = 19;
    constexpr uint8_t PIN_SD_SCK   = 18;

    // Audio MAX98357A
    constexpr uint8_t PIN_I2S_BCLK = 17;
    constexpr uint8_t PIN_I2S_LRC  = 16;
    constexpr uint8_t PIN_I2S_DIN  = 4;
    constexpr float AUDIO_GAIN = 0.5f;
    constexpr const char* AUDIO_FILE = "/song.mp3";

    // Timings
    constexpr unsigned long FAILSAFE_TIMEOUT = 500;
    constexpr unsigned long LOOP_INTERVAL_MS = 20;
    constexpr unsigned long SERVO_OPEN_TIME = 5000;
    constexpr uint8_t SERVO_PWM_TIMER = 0;
}

struct ControlerData {
    int16_t steer;
    int16_t throttle;
    bool button;
};