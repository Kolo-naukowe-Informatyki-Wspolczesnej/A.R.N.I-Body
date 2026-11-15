#pragma once
#include <Arduino.h>
#include <esp_now.h>
#include <WiFi.h>
#include "config.h"

class Receiver {
private:
    static ControlerData _incomingData;
    static unsigned long _lastRecvTime;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
    static void onDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len);
#else
    static void onDataRecv(const uint8_t* mac, const uint8_t* data, int len);
#endif

public:
    bool begin();
    bool isConnected() const;
    ControlerData getData() const;
};