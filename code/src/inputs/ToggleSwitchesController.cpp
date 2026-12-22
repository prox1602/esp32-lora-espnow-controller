#include "ToggleSwitchesController.h"

ToggleSwitchController::ToggleSwitchController() : IController(), _SwitchAlarm(20)
{
    ;
}

void ToggleSwitchController::setup()
{
    pinMode(_PINLeft, INPUT_PULLUP);
    pinMode(_PINRight, INPUT_PULLUP);

    _LeftSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftSwitchState");
    _RightSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightSwitchState");
    _ExpanderPinStatesDataBase = DeviceController::getInstance().getDataBaseOrCreate<bool>("ExpanderPinStates");
}

void ToggleSwitchController::update()
{
    if(_SwitchAlarm.ready())
    {
        const std::vector<bool>& expanderPinState = _ExpanderPinStatesDataBase->getAll();

        bool leftState = expanderPinState[_PINLeft]; 
        if(leftState == false)
            _LeftSwitchStateService->publish(0);
        else _LeftSwitchStateService->publish(1);

        bool rightState = expanderPinState[_PINRight];
        if(rightState == false)
            _RightSwitchStateService->publish(0);
        else _RightSwitchStateService->publish(1);
    }
} 