#pragma once 
#include <Arduino.h>

namespace Config 
{
    constexpr uint8_t PIN_VRX = 0; // GPIO 0 - X 
    constexpr uint8_t PIN_VRY = 1; // GPIO 1 - Y 
    constexpr uint8_t PIN_SW  = 3; // GPIO 3 - switch (zmień na 2, jeśli przepiąłeś kabelek na GPIO 2)

    constexpr int CENTER_X = 2138;
    constexpr int CENTER_Y = 2195;

    constexpr int DEADZONE = 80;

    constexpr uint8_t SERVO_MIN = 45;
    constexpr uint8_t SERVO_MAX = 135;

    constexpr uint8_t RECEIVER_MAC[6] = {0x68, 0x25, 0xDD, 0x21, 0x3D, 0xB8}; 
}

struct ControlerData
{
    int16_t steer;
    int16_t throttle;
    uint8_t servoAngle;
    bool button;
};
