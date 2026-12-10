#include <ESP32Encoder.h>
#include "RobotManagementSystem.h"
#include "ButtonsController.h"

class PotentiometerController : public IController
{
    int PINLeft = 5;
    int PINRight = 6;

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
    int PIN_ENC_DT = 42;
    int PIN_ENC_CLK = 41;
    //int PINButton = 47;
    int PINButton = 45;

    ButtonState buttonState = ButtonState::Released;

    ESP32Encoder encoder;

    Buffer<ButtonState>* EncoderButtonStateBuffer;
    Service<int>* EncoderImpulsesService;

    Alarm encoderAlarm;

    bool wasClicked = false;

    int oldImpulsesValue = 0;

public:
    EncoderController();

    void setup() override;

    void update() override;
};