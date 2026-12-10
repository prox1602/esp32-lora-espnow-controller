#include "JoysticksController.h"

JoystickController::JoystickController() : IController(), JoystickAlarm(20)
{
    LeftPosition = {0, 0, Released};
    RightPosition = {0, 0, Released};
}

JoystickController::~JoystickController()
{
    ;
}

void JoystickController::setup() 
{
    //pinMode(PIN_Left_B, INPUT_PULLUP);
    pinMode(PIN_Right_B, INPUT_PULLUP);

    Left_X_offset = analogRead(PIN_Left_X);
    Left_Y_offset = analogRead(PIN_Left_Y);
    Right_X_offset = analogRead(PIN_Right_X);
    Right_Y_offset = analogRead(PIN_Right_Y);

    LeftPositionService = DeviceController::getInstance().getServiceOrCreate<Position>("LeftJoystickPosition");
    RightPositionService = DeviceController::getInstance().getServiceOrCreate<Position>("RightJoystickPosition");
}

void JoystickController::update() 
{
    if(JoystickAlarm.ready())
    {
        LeftPosition.x = analogRead(PIN_Left_X) - Left_X_offset;
        LeftPosition.y = analogRead(PIN_Left_Y) - Left_Y_offset;
        
        //int leftState = digitalRead(PIN_Left_B);
        int leftState = 1;
        if(leftState == 1)
            LeftPosition.button_state = ButtonState(0);
        else LeftPosition.button_state = ButtonState(1);

        RightPosition.x = analogRead(PIN_Right_X) - Right_X_offset;
        RightPosition.y = analogRead(PIN_Right_Y) - Right_Y_offset;

        int rightState = digitalRead(PIN_Right_B);
        if(rightState == 1)
            RightPosition.button_state = ButtonState(0);
        else RightPosition.button_state = ButtonState(1);

        LeftPositionService->publish(LeftPosition);
        RightPositionService->publish(RightPosition);
    }
}
