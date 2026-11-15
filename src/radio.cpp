#include "radio.h"

Radio::Radio(const uint8_t* reciverMac) {
    memcpy(_reciverMac, reciverMac, 6); // Ujednolicone nazwy zmiennych
}

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void Radio::onDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status) {
#else
void Radio::onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status) {
#endif
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "OK" : "ERROR");
}

bool Radio::begin() {
    WiFi.mode(WIFI_STA);
    WiFi.setTxPower(WIFI_POWER_8_5dBm);

    if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW init error");
        return false;
    }

    esp_now_register_send_cb(Radio::onDataSent);

    memset(&_peerInfo, 0, sizeof(_peerInfo));
    memcpy(_peerInfo.peer_addr, _reciverMac, 6);
    _peerInfo.channel = 0;
    _peerInfo.encrypt = false;

    if (esp_now_add_peer(&_peerInfo) != ESP_OK) {
        Serial.println("Failed to add the receiver (Peer)!");
        return false;
    }

    Serial.println("ESP-NOW transmitter ready!");
    return true;
}

bool Radio::send(const ControlerData& data) {
    esp_err_t result = esp_now_send(_reciverMac, (const uint8_t*)&data, sizeof(data));
    return result == ESP_OK;
}