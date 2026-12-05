#include <Arduino.h>
#include <ESP32Servo.h>
#include "config.h"
#include "chassis.h"
#include "receiver.h"
#include "audio_player.h"
#include "servo_mechanism.h"

Chassis robot;
Receiver radio;
Servo armServo;
AudioPlayer audio;
ServoMechanism mechanism;

unsigned long lastLoopTime = 0;
bool lastButtonState = false;


void setup() {
    Serial.begin(115200);
    
    robot.begin();
    radio.begin();
    audio.begin();
    mechanism.begin();
}

void loop() {
    audio.update();

    if (millis() - lastLoopTime < Config::LOOP_INTERVAL_MS) return;
    lastLoopTime = millis();

    if (!radio.isConnected()) {
        robot.stop();
        return;
    }

    ControlerData data = radio.getData();

    if (data.button && !lastButtonState && !mechanism.isActive()) {
        robot.stop();
        mechanism.trigger();
        audio.play(); 
        Serial.println("STOP -> Servo OPEN + AUDIO (5s)");
    }

    lastButtonState = data.button;

    if (mechanism.update()) {
        audio.stop();
        Serial.println("AUDIO STOP -> Servo CLOSED -> Driving unlocked");
    }

    if (mechanism.isActive()) {
        robot.stop();
    } else {
        robot.drive(data.throttle, data.steer);
    }

    Serial.printf("In [Thr:%4d, Str:%4d] ===> Motors [L:%4d%% | R:%4d%%]\n",
                  data.throttle, data.steer, robot.getLeftSpeed(), robot.getRightSpeed());
}