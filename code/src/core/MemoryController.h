#pragma once
#include "RobotManagementSystem.h"
#include <Preferences.h>
#include "Package.h"
#include "OutputController.h"

class MemoryController : public IController
{
    Preferences Memory;

    Buffer<String>* LogBuffer;
    Service<RadioSetting>* RadioSettingService;
    Service<MixerSetting>* MixerSettingService;
    Service<CommunicationMode>* Mode;

    Trigger* _SaveModeTrigger;
    Trigger* _SaveRadioSettingsTrigger;
    Trigger* _SaveMixerSettingsTrigger;


    void saveRadioSetting();
    void loadRadioSetting();

    void saveOutputSetting();
    void loadOutputSetting();

    void saveModeSetting();
    void loadModeSetting();

public:
    MemoryController();

    void setup() override;

    void update() override;
};