#include <Arduino.h>
#include "config.h"
#include "joystick.h"
#include "radio.h"

Joystick joystick(
    Config::PIN_VRX, 
    Config::PIN_VRY, 
    Config::PIN_SW, 
    Config::CENTER_X, 
    Config::CENTER_Y, 
    Config::DEADZONE
);

Radio radio(Config::RECEIVER_MAC);

void setup() { // Dodane nawiasy ()
    Serial.begin(115200);
    joystick.begin();
    radio.begin();
}

void loop() {
    ControlerData data = joystick.read(); 
    radio.send(data);

    Serial.printf("Send -> Turn: %4d%% (%3d°) | Acc: %4d%% | SW: %d\n", 
                  data.steer, data.servoAngle, data.throttle, data.button);

    delay(20);
}