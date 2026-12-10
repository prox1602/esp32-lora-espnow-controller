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
    Position LeftPosition;
    Position RightPosition;

    int Left_X_offset;
    int Left_Y_offset;
    int Right_X_offset;
    int Right_Y_offset;

    int PIN_Left_X = 1;
    int PIN_Left_Y = 2;
    //int PIN_Left_B = 45;
    int PIN_Right_X = 3;
    int PIN_Right_Y = 4;
    int PIN_Right_B = 46;

    Service<Position>* LeftPositionService;
    Service<Position>* RightPositionService;

    Alarm JoystickAlarm;

public:
    JoystickController();
    ~JoystickController();

    void setup() override;
    void update() override;
};