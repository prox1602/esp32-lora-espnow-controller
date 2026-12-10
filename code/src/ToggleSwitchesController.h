#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"

class ToggleSwitchController : public IController
{
    int PINLeft = 39;
    int PINRight = 40;

    Service<int16_t>* LeftSwitchStateService;
    Service<int16_t>* RightSwitchStateService;

    Alarm SwitchAlarm;

public:
    ToggleSwitchController();

    void setup() override;

    void update() override;
};