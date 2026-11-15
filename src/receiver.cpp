#include "receiver.h"

ControlerData Receiver::_incomingData = {0, 0, 0, false};
unsigned long Receiver::_lastRecvTime = 0;

#if ESP_IDF_VERSION >= ESP_IDF_VERSION_VAL(5, 0, 0)
void Receiver::onDataRecv(const esp_now_recv_info_t* info, const uint8_t* data, int len) {
#else
void Receiver::onDataRecv(const uint8_t* mac, const uint8_t* data, int len) {
#endif
    if (len == sizeof(_incomingData)) {
        memcpy(&_incomingData, data, sizeof(_incomingData));
        _lastRecvTime = millis();
    }
}

bool Receiver::begin() {
    WiFi.mode(WIFI_STA);

    if (esp_now_init() != ESP_OK) {
        Serial.println("ESP-NOW initialization error!");
        return false;
    }

    esp_now_register_recv_cb(Receiver::onDataRecv);
    Serial.println("2WD receiver ready!");
    return true;
}

bool Receiver::isConnected() const {
    return (millis() - _lastRecvTime) <= Config::FAILSAFE_TIMEOUT;
}

ControlerData Receiver::getData() const {
    return _incomingData;
}