#pragma once
#include <Arduino.h>
#include "config.h"

class Joystick {
    private:
        uint8_t _pinX, _pinY, _pinSw;
        int _centerX, _centerY, _deadzone; 
        int16_t processAxis(int rawVal, int center) const;
    
    public:
        Joystick(uint8_t pinX, uint8_t pinY, uint8_t pinSw, int centerX, int centerY, int deadzone);
        void begin();
        ControlerData read() const;
};