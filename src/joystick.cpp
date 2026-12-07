#include "joystick.h"

Joystick::Joystick(uint8_t pinX, uint8_t pinY, uint8_t pinSw, int centerX, int centerY, int deadzone)
    : _pinX(pinX), _pinY(pinY), _pinSw(pinSw), 
      _centerX(centerX), _centerY(centerY), _deadzone(deadzone) {}

void Joystick::begin(){
    pinMode(_pinSw, INPUT_PULLUP);
    analogReadResolution(12);

    long sumX = 0, sumY = 0;
    for(int i = 0; i < 32; i++) {
        sumX += analogRead(_pinX);
        sumY += analogRead(_pinY);
        delay(2);
    }
    _centerX = sumX / 32;
    _centerY = sumY / 32;
}

int16_t Joystick::processAxis(int rawVal, int center) const {
    if (abs(rawVal - center) <= _deadzone) return 0;

    if (rawVal < center) 
    {
        return constrain(map(rawVal, 0, center - _deadzone, -100, 0), -100, 0);    
    } else {
        return constrain(map(rawVal, center + _deadzone, 4095, 0, 100), 0, 100);
    }
}

ControlerData Joystick::read() const {
    ControlerData data;
    long sumX = 0;
    long sumY = 0;
    const int samples = 8;

    for (int i = 0; i < samples; i++) {
        sumX += analogRead(_pinX);
        sumY += analogRead(_pinY);
    }

    int rawX = sumX / samples;
    int rawY = sumY / samples;

    data.steer      = processAxis(rawX, _centerX);
    data.throttle   = processAxis(rawY, _centerY);
    data.button     = !digitalRead(_pinSw);

    return data;
}