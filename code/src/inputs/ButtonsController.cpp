#include "ButtonsController.h"

ButtonController::ButtonController() : IController(), _ButtonAlarm(20)
{
    ;
}

void ButtonController::setup()
{
    _ButtonsStatesService = DeviceController::getInstance().getServiceOrCreate<std::vector<ButtonState>>("ButtonsStates");
    _ExpanderPinStatesDataBase = DeviceController::getInstance().getDataBaseOrCreate<bool>("ExpanderPinStates");

    _ButtonsStates = std::vector<ButtonState>(6, ButtonState::Released);

    _ButtonsStatesService->publish(_ButtonsStates);
}

void ButtonController::update()
{
    if(_ButtonAlarm.ready())
    {  
        const std::vector<bool>& buttonPressed = _ExpanderPinStatesDataBase->getAll();
        
        if(buttonPressed.size() < 16) return;

        for(int i = 0; i < _ButtonsPINs.size(); i++)
        {
            if(_ButtonsStates[i] == ButtonState::Clicked)
                _ButtonsStates[i] = ButtonState::Pressed;

            if(buttonPressed[_ButtonsPINs[i]] == true && _ButtonsStates[i] != ButtonState::Pressed)
                _ButtonsStates[i] = ButtonState::Clicked;
            else if(buttonPressed[_ButtonsPINs[i]] == false)
                _ButtonsStates[i] = ButtonState::Released;
        }
    
        _ButtonsStatesService->publish(_ButtonsStates);
    }
}