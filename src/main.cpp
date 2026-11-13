#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>

const int PIN_VRX = 0; // GPIO 0 - X 
const int PIN_VRY = 1; // GPIO 1 - Y 
const int PIN_SW  = 3; // GPIO 3 - switch (zmień na 2, jeśli przepiąłeś kabelek na GPIO 2)

const int CENTER_X = 2138;
const int CENTER_Y = 2195;

const int DEADZONE = 80;

uint8_t receiverMac[] = {0x68, 0x25, 0xDD, 0x21, 0x3D, 0xB8};

typedef struct struct_message {
  int16_t steer;
  int16_t throttle;   
  uint8_t servoAngle;
  bool button;gi
} struct_message;

struct_message data;
esp_now_peer_info_t peerInfo;

int16_t processAxis(int rawVal, int center, int deadzone) {
  if (abs(rawVal - center) <= deadzone) return 0;

  if (rawVal < center) {
    return constrain(map(rawVal, 0, center - deadzone, -100, 0), -100, 0);
  } else {
    return constrain(map(rawVal, center + deadzone, 4095, 0, 100), 0, 100);
  }
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void OnDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
#else
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
#endif
  Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "BLAD");
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_SW, INPUT_PULLUP);
  analogReadResolution(12);

  WiFi.mode(WIFI_STA);
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  if (esp_now_init() != ESP_OK) {
    Serial.println("Błąd inicjalizacji ESP-NOW!");
    return;
  }

  esp_now_register_send_cb(OnDataSent);

  memcpy(peerInfo.peer_addr, receiverMac, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;

  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add the receiver (Peer)!");
    return;
  }
  
  Serial.println("ESP-NOW transmitter ready!");
}

void loop() {
  int rawX = analogRead(PIN_VRX);
  int rawY = analogRead(PIN_VRY);

  data.steer      = processAxis(rawX, CENTER_X, DEADZONE);
  data.throttle   = processAxis(rawY, CENTER_Y, DEADZONE);
  data.servoAngle = map(data.steer, -100, 100, 45, 135);
  data.button     = !digitalRead(PIN_SW);

  esp_now_send(receiverMac, (uint8_t *) &data, sizeof(data));

  Serial.printf("Wysyłam -> Skręt: %4d%% (%3d°) | Gaz: %4d%% | SW: %d\n", 
                data.steer, data.servoAngle, data.throttle, data.button);

  delay(20);
}