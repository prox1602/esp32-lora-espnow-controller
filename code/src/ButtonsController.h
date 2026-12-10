#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"
#include <vector>

enum ButtonState
{
    Released, Pressed, Clicked
};

class ButtonController : public IController
{
    std::vector<int> ButtonsPINs = {7, 17, 18, 38, 48, 21};

    std::vector<ButtonState> ButtonsStates;

    Service<std::vector<ButtonState>>* ButtonsStatesService;

    Alarm ButtonAlarm;

public:
    ButtonController();

    void setup() override;

    void update() override;
};