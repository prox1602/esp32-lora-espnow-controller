#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"

class ToggleSwitchController : public IController
{
    int _PINLeft = 10; //expander pb2
    int _PINRight = 11; //expander pb3

    Service<int16_t>* _LeftSwitchStateService;
    Service<int16_t>* _RightSwitchStateService;
    DataBase<bool>* _ExpanderPinStatesDataBase;

    Alarm _SwitchAlarm;

public:
    ToggleSwitchController();

    void setup() override;

    void update() override;
};