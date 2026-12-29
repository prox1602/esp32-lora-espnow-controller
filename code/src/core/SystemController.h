#include <Arduino.h>
#include "OutputController.h"
#include "RobotManagementSystem.h"
#include <array>

enum class SystemMode
{
    MainPage, Menu, Log, ModeSetting, FreqSetting, PowerSetting, SfSetting, BwSetting, MixerSetting, SourceChoosing,
    SourceTesting, SourceList
};

class SystemController : public IController
{
    MixerSetting currentMixerSetting;
    RadioSetting currentRadioSetting;

    Service<CommunicationMode>* Mode;
    Service<RadioSetting>* RadioSettingService;
    Service<MixerSetting>* MixerSettingService;

    Buffer<String>* LogBuffer;

    SystemMode systemMode = SystemMode::MainPage;
    Service<std::array<String, 8>>* ScreenContentService;

    Buffer<ButtonState>* EncoderButtonStateBuffer;
    Service<int>* EncoderImpulsesService;
    Service<std::vector<ButtonState>>* _ButtonsStatesService;

    Trigger* _SaveModeTrigger;
    Trigger* _SaveRadioSettingsTrigger;
    Trigger* _SaveMixerSettingsTrigger;


    Alarm LogicAlarm;
    Alarm UIRefreshAlarm;

    String LogArray[8] = {"", "", "", "", "", "", "", ""};

    int currentChoosenPosition = 0; //pomocnicza zmienna do pamietania aktualnej wybranej pozycji np w menu
    int currentLineScrolled = 0; ///pierwsza aktualna pierwsza linia listy

    const int PIN_SDA = 8;
    const int PIN_SCL = 9;

    void pushToLog(String message);

    int lastEncoderImpulses = 0;

    int channelToChoose = 0;
    int sourceToTest = 0;

    Service<Position>* _LeftPositionService;
    Service<Position>* _RightPositionService;
    Service<int16_t>* LeftValueService;
    Service<int16_t>* RightValueService;
    Service<int16_t>* _LeftSwitchStateService;
    Service<int16_t>* _RightSwitchStateService;
public:
    SystemController();

    void setup() override;

    void update() override;
};