#include "joystick.h"

Joystick::Joystick(uint8_t pinX, uint8_t pinY, uint8_t pinSw, int centerX, int centerY, int deadzone)
    : _pinX(pinX), _pinY(pinY), _pinSw(pinSw), 
      _centerX(centerX), _centerY(centerY), _deadzone(deadzone) {}

void Joystick::begin(){
    pinMode(_pinSw, INPUT_PULLUP);
    analogReadResolution(12);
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
    int rawX = analogRead(_pinX);
    int rawY = analogRead(_pinY);

    data.steer      = processAxis(rawX, _centerX);
    data.throttle   = processAxis(rawY, _centerY);
    data.servoAngle = map(data.steer, -100, 100, 45, 135);
    data.button     = !digitalRead(_pinSw);

    return data;
}
