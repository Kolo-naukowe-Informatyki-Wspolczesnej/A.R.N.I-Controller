#include <Arduino.h>

const int PIN_VRX = 0; // GPIO 0 - X 
const int PIN_VRY = 1; // GPIO 1 - Y 
const int PIN_SW  = 2; // GPIO 3 - switch

const int CENTER_X = 2138;
const int CENTER_Y = 2195;

const int DEADZONE = 80;

int processAxis(int rawVal, int center, int deadzone) {
  if (abs(rawVal - center) <= deadzone) return 0;

  if (rawVal < center) {
    return map(rawVal, 0, center - deadzone, -100, 0);
  } else {
    return map(rawVal, center + deadzone, 4095, 0, 100);
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SW, INPUT_PULLUP);
  analogReadResolution(12);
}

void loop() {
  int valX = analogRead(PIN_VRX);
  int valY = analogRead(PIN_VRY);
  bool isPressed = !digitalRead(PIN_SW);

  int steer = processAxis(valX, CENTER_X, DEADZONE);
  int throttle = processAxis(valY, CENTER_Y, DEADZONE);

  int servoAngle = map(steer, -100, 100, 45, 135);

  Serial.print("Skręt (%): ");
  Serial.print(steer);
  Serial.print("\t | Kąt serwa: ");
  Serial.print(servoAngle);
  Serial.print("°\t | Gaz (%): ");
  Serial.print(throttle);
  Serial.print("\t | Przycisk: ");
  Serial.println(isPressed ? "1" : "0");

  delay(50);
}
