#include "ToggleSwitchesController.h"

ToggleSwitchController::ToggleSwitchController() : IController(), SwitchAlarm(20)
{
    ;
}

void ToggleSwitchController::setup()
{
    pinMode(PINLeft, INPUT_PULLUP);
    pinMode(PINRight, INPUT_PULLUP);

    LeftSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftSwitchState");
    RightSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightSwitchState");
}

void ToggleSwitchController::update()
{
    if(SwitchAlarm.ready())
    {
        int leftState = digitalRead(PINLeft);
        if(leftState == 1)
            LeftSwitchStateService->publish(0);
        else LeftSwitchStateService->publish(1);

        int rightState = digitalRead(PINRight);
        if(rightState == 1)
            RightSwitchStateService->publish(0);
        else RightSwitchStateService->publish(1);
    }
} 