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
    std::vector<int> _ButtonsPINs = {0, 1, 2, 3, 4, 5};


    std::vector<ButtonState> _ButtonsStates;

    Service<std::vector<ButtonState>>* _ButtonsStatesService;
    DataBase<bool>* _ExpanderPinStatesDataBase;

    Alarm _ButtonAlarm;

public:
    ButtonController();

    void setup() override;

    void update() override;
};