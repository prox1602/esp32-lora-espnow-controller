#include "ButtonsController.h"

ButtonController::ButtonController() : IController(), ButtonAlarm(20)
{
    ;
}

void ButtonController::setup()
{
    for(auto Bpin : ButtonsPINs)
        pinMode(Bpin, INPUT_PULLUP);

    ButtonsStatesService = DeviceController::getInstance().getServiceOrCreate<std::vector<ButtonState>>("ButtonsStates");

    ButtonsStates = std::vector<ButtonState>(6, ButtonState::Released);

    ButtonsStatesService->publish(ButtonsStates);
}

void ButtonController::update()
{
    if(ButtonAlarm.ready())
    {    
        for(int i = 0; i < ButtonsPINs.size(); i++)
        {
            int buttonRead = digitalRead(ButtonsPINs[i]);

            if(ButtonsStates[i] == ButtonState::Clicked)
                ButtonsStates[i] = ButtonState::Pressed;

            if(buttonRead == 0 && ButtonsStates[i] != Pressed)
                ButtonsStates[i] = ButtonState::Clicked;
            else if(buttonRead == 1)
                ButtonsStates[i] == ButtonState::Released;
        }
    
        ButtonsStatesService->publish(ButtonsStates);
    }
}