#include <Arduino.h>
#include "OutputController.h"
#include "RobotManagementSystem.h"
#include <array>

enum class SystemMode
{
    MainPage, Menu, Log, ModeSetting, MappingPage
};

class SystemController : public IController
{
    MixerSetting currentMixerSetting;
    RadioSetting currentRadioSetting;

    Service<CommunicationMode>* Mode;
    Service<RadioSetting>* RadioSettingService;
    Service<MixerSetting>* MixerSettingService;

    Buffer<String>* LogBuffer;

    SystemMode systemMode = SystemMode::Menu;
    Service<std::array<String, 8>>* ScreenContentService;

    Buffer<ButtonState>* EncoderButtonStateBuffer;
    Service<int>* EncoderImpulsesService;

    Alarm RefreshAlarm;

    String LogArray[8] = {"", "", "", "", "", "", "", ""};

    int currentChoosenPosition = 0; //pomocnicza zmienna do pamietania aktualnej wybranej pozycji np w menu
    int currentLineScrolled = 0; ///pierwsza aktualna pierwsza linia listy

    void pushToLog(String message);
public:
    SystemController();

    void setup() override;

    void update() override;
};