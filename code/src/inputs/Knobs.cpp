#include "Knobs.h"

PotentiometerController::PotentiometerController() : IController(), PotentiometerAlarm(20)
{
    ;
}

PotentiometerController::~PotentiometerController()
{
    ;
}

void PotentiometerController::setup()
{
    pinMode(PINLeft, INPUT);
    pinMode(PINRight, INPUT);

    LeftValueService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftValue");
    RightValueService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightValue");
}

void PotentiometerController::update()
{
    if(PotentiometerAlarm.ready())
    {
        LeftValue = analogRead(PINLeft);
        RightValue = analogRead(PINRight);

        LeftValueService->publish(LeftValue);
        RightValueService->publish(RightValue);
    }
}

EncoderController::EncoderController() : IController(), _encoderAlarm(20), _buttonAlarm(20)
{
    ;
}

void EncoderController::setup()
{
    _EncoderButtonStateBuffer = DeviceController::getInstance().getBufferOrCreate<ButtonState>("EncoderButtonState");
    _EncoderImpulsesService = DeviceController::getInstance().getServiceOrCreate<int>("EncoderImpulses");
    _ExpanderPinStatesDataBase = DeviceController::getInstance().getDataBaseOrCreate<bool>("ExpanderPinStates");

    pinMode(_PIN_ENC_DT, INPUT_PULLUP);
    pinMode(_PIN_ENC_CLK, INPUT_PULLUP);

    _encoder.attachHalfQuad(_PIN_ENC_DT, _PIN_ENC_CLK); 
    _encoder.setCount(0);

}

void EncoderController::update()
{
    if(_buttonAlarm.ready())
    {
        bool button = _ExpanderPinStatesDataBase->getAll()[_PINButton];
        
        if(_buttonState == ButtonState::Clicked)
            _buttonState = ButtonState::Pressed;
        if(button == true && _buttonState == ButtonState::Released)
        {
            _buttonState = ButtonState::Clicked;
            _wasClicked = true;
        }
        else if(button == false)
            _buttonState = ButtonState::Released;
    }

    if(_encoderAlarm.ready())
    {
        long impulses = _encoder.getCount() / 2;

        //_EncoderImpulsesService->publish(impulses - _oldImpulsesValue);
        _EncoderImpulsesService->publish(impulses);
        _oldImpulsesValue = impulses;
        
        if(_wasClicked)
        {
            _EncoderButtonStateBuffer->push(ButtonState::Clicked);
            _wasClicked = false;
        }
        //else 
        //{
        //    EncoderButtonStateBuffer->push(buttonState);
        //}
    }
}