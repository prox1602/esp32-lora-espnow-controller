#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"
#include <SPI.h>
#include <RadioLib.h>
#include "Package.h"

class RadioController : public IController
{
    int PIN_CS;
    int PIN_MOSI;
    int PIN_SCK;
    int PIN_MISO;
    int PIN_RST;
    int PIN_DIO1;
    int PIN_BUSY;
    
    SX1281 radio = new Module(PIN_CS, PIN_DIO1, PIN_RST, PIN_BUSY);

    Buffer<String>* LogBuffer;
    Service<Package>* MessageService;
    Service<CommunicationMode>* Mode;

    Alarm _TransmitAlarm;

    bool isOn;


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