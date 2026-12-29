#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"
#include <SPI.h>
#include <RadioLib.h>
#include "Package.h"

class RadioController : public IController
{
    int PIN_CS = 10;
    int PIN_MOSI = 11;
    int PIN_SCK = 12;
    int PIN_MISO = 13;
    int PIN_RST = 14;
    int PIN_DIO1 = 15;
    int PIN_BUSY = 16;
    int PIN_TX_EN = 17;
    int PIN_RX_EN = 18;
    
    SX1281 radio = new Module(PIN_CS, PIN_DIO1, PIN_RST, PIN_BUSY);

    Buffer<String>* LogBuffer;
    Service<Package>* MessageService;
    Service<CommunicationMode>* Mode;

    Alarm _TransmitAlarm;

    bool isOn;

    bool isInitialized = false;

    RadioSetting currentSetting;

    Service<RadioSetting>* RadioSettingService;

    void transmit(const Package& package);

    bool updateFrequency();
    bool updatePower();
    bool updateSF();
    bool updateBW();
    
public:
    RadioController();

    void setup() override;

    void update() override;

    void sleepLoRa();

    void wakeUpLoRa();
};