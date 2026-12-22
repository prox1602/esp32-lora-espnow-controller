#include "JoysticksController.h"

JoystickController::JoystickController() : IController(), _JoystickAlarm(20)
{
    _LeftPosition = {0, 0, Released};
    _RightPosition = {0, 0, Released};
}

JoystickController::~JoystickController()
{
    ;
}

void JoystickController::setup() 
{
    _Left_X_offset = analogRead(_PIN_Left_X);
    _Left_Y_offset = analogRead(_PIN_Left_Y);
    _Right_X_offset = analogRead(_PIN_Right_X);
    _Right_Y_offset = analogRead(_PIN_Right_Y);

    _LeftPositionService = DeviceController::getInstance().getServiceOrCreate<Position>("LeftJoystickPosition");
    _RightPositionService = DeviceController::getInstance().getServiceOrCreate<Position>("RightJoystickPosition");
    _ExpanderPinStatesDataBase = DeviceController::getInstance().getDataBaseOrCreate<bool>("ExpanderPinStates");
}

void JoystickController::update() 
{
    if(_JoystickAlarm.ready())
    {
        const std::vector<bool>& buttonPressed = _ExpanderPinStatesDataBase->getAll();

        _LeftPosition.x = analogRead(_PIN_Left_X) - _Left_X_offset;
        _LeftPosition.y = analogRead(_PIN_Left_Y) - _Left_Y_offset;
        
        bool leftState = buttonPressed[_PIN_Left_B];
        if(leftState == false)
            _LeftPosition.button_state = ButtonState::Released;
        else _LeftPosition.button_state = ButtonState::Pressed;

        _RightPosition.x = analogRead(_PIN_Right_X) - _Right_X_offset;
        _RightPosition.y = analogRead(_PIN_Right_Y) - _Right_Y_offset;

        bool rightState = buttonPressed[_PIN_Right_B];
        if(rightState == false)
            _RightPosition.button_state = ButtonState::Released;
        else _RightPosition.button_state = ButtonState::Pressed;

        _LeftPositionService->publish(_LeftPosition);
        _RightPositionService->publish(_RightPosition);
    }
}
