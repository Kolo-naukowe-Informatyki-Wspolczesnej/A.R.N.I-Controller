#pragma once
#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include "config.h" 

class Radio {
    private: 
        uint8_t _reciverMac[6];
        esp_now_peer_info_t _peerInfo;

    #if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
        static void onDataSent(const wifi_tx_info_t *info, esp_now_send_status_t status);
    #else
        static void onDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
    #endif

    public:
        Radio(const uint8_t* reciverMac);
        bool begin();
        bool send(const ControlerData& data);
};