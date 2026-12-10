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

EncoderController::EncoderController() : IController(), encoderAlarm(100)
{
    ;
}

void EncoderController::setup()
{
    EncoderButtonStateBuffer = DeviceController::getInstance().getBufferOrCreate<ButtonState>("EncoderButtonState");
    EncoderImpulsesService = DeviceController::getInstance().getServiceOrCreate<int>("EncoderImpulses");

    pinMode(PINButton, INPUT_PULLUP);

    pinMode(PIN_ENC_DT, INPUT_PULLUP);
    pinMode(PIN_ENC_CLK, INPUT_PULLUP);

    encoder.attachHalfQuad(PIN_ENC_DT, PIN_ENC_CLK); 
    encoder.setCount(0);

}

void EncoderController::update()
{
    int button = digitalRead(PINButton);

    if(buttonState == ButtonState::Clicked)
        buttonState = ButtonState::Pressed;
    if(button == 0 && buttonState == ButtonState::Released)
    {
        buttonState = ButtonState::Clicked;
        wasClicked = true;
    }
    else if(button == 1)
        buttonState = ButtonState::Released;

    if(encoderAlarm.ready())
    {
        long impulses = encoder.getCount() / 2;

        EncoderImpulsesService->publish(impulses - oldImpulsesValue);
        oldImpulsesValue = impulses;
        
        if(wasClicked)
        {
            EncoderButtonStateBuffer->push(ButtonState::Clicked);
            wasClicked = false;
        }
        //else 
        //{
        //    EncoderButtonStateBuffer->push(buttonState);
        //}
    }
}