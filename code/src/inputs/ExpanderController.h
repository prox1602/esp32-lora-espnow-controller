#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"
#include <Adafruit_MCP23X17.h>
#include <vector>

class ExpanderController : public IController
{
    const int _PIN_SDA = 8;
    const int _PIN_SCL = 9;

    Alarm _ExpanderReadAlarm;

    Adafruit_MCP23X17 _mcp;
    bool _connected = false;

    uint16_t _pinStates;

    DataBase<bool>* _ExpanderPinStatesDataBase;

    std::vector<bool> _PinStatesVector;

    const std::vector<bool>& _convertData();
public:
    ExpanderController();

    void setup() override;

    void update() override;

    bool isConnected() const;

};