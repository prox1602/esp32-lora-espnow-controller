#include "ExpanderController.h"
#include <Wire.h>


ExpanderController::ExpanderController() : _ExpanderReadAlarm(20)
{
    ;
}

void ExpanderController::setup()
{
    _ExpanderPinStatesDataBase = DeviceController::getInstance().getDataBaseOrCreate<bool>("ExpanderPinStates");

    _pinStates = 0xFFFF;

    _PinStatesVector.assign(16, false);

    _ExpanderPinStatesDataBase->setData(_convertData());

    /*
    Wire.begin(_PIN_SDA, _PIN_SCL);
    Wire.setClock(400000);
    */ // setup Wire przeniesiony do systemController

    if(!_mcp.begin_I2C())
    {
        _connected = false;
        return;
    }

    _connected = true;

    for(uint8_t pin = 0; pin < 16; pin++)
    {
        _mcp.pinMode(pin, INPUT_PULLUP);
    }
}

void ExpanderController::update()
{
    if(_ExpanderReadAlarm.ready())
    {
        if(!_connected)
            return;
            
        _pinStates = _mcp.readGPIOAB();

        _ExpanderPinStatesDataBase->setData(_convertData());
    }
}

bool ExpanderController::isConnected() const
{
    return this->_connected;
}

const std::vector<bool>& ExpanderController::_convertData() 
{
    for(uint8_t pin = 0; pin < 16; pin++)
    {
        _PinStatesVector[pin] = (bitRead(_pinStates, pin) == 0);
    }

    return _PinStatesVector;
}