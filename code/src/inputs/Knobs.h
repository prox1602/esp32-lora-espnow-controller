#include <ESP32Encoder.h>
#include "RobotManagementSystem.h"
#include "ButtonsController.h"

class PotentiometerController : public IController
{
    int PINLeft = 6;
    int PINRight = 7;

    int LeftValue;
    int RightValue;

    Service<int16_t>* LeftValueService;
    Service<int16_t>* RightValueService;

    Alarm PotentiometerAlarm;

public:
    PotentiometerController();
    ~PotentiometerController();

    void setup() override;

    void update() override;
};

class EncoderController : public IController
{
    int _PIN_ENC_DT = 21;
    int _PIN_ENC_CLK = 36;
    int _PINButton = 2; //expander pa6

    ButtonState _buttonState = ButtonState::Released;

    ESP32Encoder _encoder;

    Buffer<ButtonState>* _EncoderButtonStateBuffer;
    Service<int>* _EncoderImpulsesService;
    DataBase<bool>* _ExpanderPinStatesDataBase;

    Alarm _encoderAlarm;
    Alarm _buttonAlarm;

    bool _wasClicked = false;

    int _oldImpulsesValue = 0;

public:
    EncoderController();

    void setup() override;

    void update() override;
};