#pragma once
#include <Arduino.h>
#include <WiFi.h>
#include <esp_now.h>
#include "RobotManagementSystem.h"
#include "Package.h"

class ESPnowController : public IController
{
    uint8_t adress[6] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF};

    esp_now_peer_info_t peerInfo;

    Buffer<String>* LogBuffer;
    Service<Package>* MessageService;
    Service<CommunicationMode>* Mode;

    Alarm TransmitAlarm;

    bool isOn;

    void transmit(const Package& package);
public:
    ESPnowController();

    void setup() override;

    void update() override;

    void sleepEspNow();

    void wakeUpEspNow();
};