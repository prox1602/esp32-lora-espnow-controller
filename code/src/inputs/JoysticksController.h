#pragma once
#include <Arduino.h>
#include "ButtonsController.h"

struct Position
{
    int x;
    int y;
    ButtonState button_state;
};

class JoystickController : public IController
{
    Position _LeftPosition;
    Position _RightPosition;

    int _Left_X_offset;
    int _Left_Y_offset;
    int _Right_X_offset;
    int _Right_Y_offset;

    int _PIN_Left_X = 2;
    int _PIN_Left_Y = 1;
    int _PIN_Left_B = 8; //expander pb0
    int _PIN_Right_X = 5;
    int _PIN_Right_Y = 4;
    int _PIN_Right_B = 9; //expadner pb1

    Service<Position>* _LeftPositionService;
    Service<Position>* _RightPositionService;
    DataBase<bool>* _ExpanderPinStatesDataBase;

    Alarm _JoystickAlarm;

public:
    JoystickController();
    ~JoystickController();

    void setup() override;
    void update() override;
};