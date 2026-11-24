#include <Arduino.h>
#include <ESP32Servo.h>
#include <SPI.h>
#include <SD.h>
#include "AudioFileSourceSD.h"
#include "AudioGeneratorMP3.h"
#include "AudioOutputI2S.h"

#include "config.h"
#include "chassis.h"
#include "receiver.h"

Chassis robot;
Receiver radio;
Servo armServo;

AudioGeneratorMP3 *mp3 = nullptr;
AudioFileSourceSD *file = nullptr;
AudioOutputI2S *out = nullptr;
bool sdReady = false;

bool isServoSequenceActive = false;
unsigned long servoOpenStartTime = 0;
unsigned long lastLoopTime = 0;
bool lastButtonState = false;

void startAudio() {
    if (!sdReady) {
        Serial.println("Brak karty SD - pomijam dzwiek");
        return;
    }
    if (mp3->isRunning()) mp3->stop();
    if (file) {
        delete file;
        file = nullptr;
    }

    file = new AudioFileSourceSD("/song.mp3");
    if (file->isOpen()) {
        mp3->begin(file, out);
    } else {
        Serial.println("Nie znaleziono pliku /song.mp3!");
    }
}

void stopAudio() {
    if (mp3 && mp3->isRunning()) {
        mp3->stop();
    }
    if (file) {
        delete file;
        file = nullptr;
    }
}

void setup() {
    Serial.begin(115200);

    robot.begin();
    radio.begin();

    ESP32PWM::allocateTimer(2);
    armServo.setPeriodHertz(50);
    armServo.attach(Config::PIN_SERVO, 500, 2400);
    armServo.write(Config::SERVO_CLOSE_ANGLE);

    SPI.begin(Config::PIN_SD_SCK, Config::PIN_SD_MISO, Config::PIN_SD_MOSI, Config::PIN_SD_CS);
    if (SD.begin(Config::PIN_SD_CS)) {
        sdReady = true;
        Serial.println("Karta SD gotowa!");
    } else {
        Serial.println("BLAD: Nie wykryto karty SD!");
    }

    out = new AudioOutputI2S();
    out->SetPinout(Config::PIN_I2S_BCLK, Config::PIN_I2S_LRC, Config::PIN_I2S_DIN);
    out->SetGain(0.5f);
    mp3 = new AudioGeneratorMP3();
}

void loop() {
    if (mp3 && mp3->isRunning()) {
        if (!mp3->loop()) {
            stopAudio();
        }
    }

    if (millis() - lastLoopTime < 20) {
        return;
    }
    lastLoopTime = millis();

    if (!radio.isConnected()) {
        robot.stop();
        return;
    }

    ControlerData data = radio.getData();

    if (data.button && !lastButtonState && !isServoSequenceActive) {
        robot.stop();
        armServo.write(Config::SERVO_OPEN_ANGLE);
        startAudio();
        isServoSequenceActive = true;
        servoOpenStartTime = millis();
        Serial.println("STOP -> Serwo OTWARTE + MUZYKA (5s)");
    }
    lastButtonState = data.button;

    if (isServoSequenceActive) {
        robot.stop();

        if (millis() - servoOpenStartTime >= Config::SERVO_OPEN_TIME) {
            stopAudio();
            armServo.write(Config::SERVO_CLOSE_ANGLE);
            isServoSequenceActive = false;
            Serial.println("MUZYKA STOP -> Serwo ZAMKNIETE -> Jazda odblokowana");
        }
    } else {
        robot.drive(data.throttle, data.steer);
    }

    Serial.printf("In [Thr:%4d, Str:%4d] ===> Motors [L:%4d%% | R:%4d%%]\n", 
                  data.throttle, data.steer, robot.getLeftSpeed(), robot.getRightSpeed());
}