#include <Arduino.h>
#include "config.h"
#include "chassis.h"
#include "receiver.h"

Chassis robot;
Receiver radio;

void setup() {
    Serial.begin(115200);
    
    robot.begin();
    radio.begin();
}

void loop() {
    if (!radio.isConnected()) {
        robot.stop();
        delay(20);
        return;
    }

    ControlerData data = radio.getData();
    robot.drive(data.throttle, data.steer);

    Serial.printf("In [Thr:%4d, Str:%4d] ===> Motors [L:%4d%% | R:%4d%%]\n", 
                  data.throttle, data.steer, robot.getLeftSpeed(), robot.getRightSpeed());

    delay(20);
}