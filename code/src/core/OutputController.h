#pragma once
#include <Arduino.h>
#include "RobotManagementSystem.h"
#include "Package.h"
#include <functional>
#include "JoysticksController.h"

static constexpr const char* INPUT_NAMES[] = {
    "NONE", "JOY_LEFT_X", "JOY_LEFT_Y", "JOY_LEFT_B", "JOY_RIGHT_X",
    "JOY_RIGHT_Y", "JOY_RIGHT_B", "POTENTIOMETR_A", "POTENTIOMETR_B",
    "SWITCH_A", "SWITCH_B", "BUTTON_1", "BUTTON_2", "BUTTON_3", "BUTTON_4",
    "BUTTON_5", "BUTTON_6"
};

enum class InputSource : uint8_t
{
    NONE = 0,
    JOY_LEFT_X = 1,
    JOY_LEFT_Y = 2,
    JOY_LEFT_B = 3,
    JOY_RIGHT_X = 4,
    JOY_RIGHT_Y = 5,
    JOY_RIGHT_B = 6,
    POTENTIOMETR_A = 7,
    POTENTIOMETR_B = 8,
    SWITCH_A = 9,
    SWITCH_B = 10,
    BUTTON_1 = 11,
    BUTTON_2 = 12,
    BUTTON_3 = 13,
    BUTTON_4 = 14,
    BUTTON_5 = 15,
    BUTTON_6 = 16

};

struct MixerSetting
{
    InputSource channelMap[17];

    bool operator==(const MixerSetting &a) const
    {
        for(int i = 0; i < 16; i++)
        {
            if(this->channelMap[i] != a.channelMap[i])
                return false;
        }
        return true;
    }

    bool operator!=(const MixerSetting &a) const
    {
        return !(*this==a);
    }
};

class OutputController : public IController
{
    MixerSetting currentSetting;

    std::function<int16_t()> inputReaders[17];

    Alarm OutputAlarm;

    Service<Package>* MessageService;
    Service<MixerSetting>* MixerSettingService;

    Service<Position>* LeftJoystickService;
    Service<Position>* RightJoystickService;

    Service<int16_t>* LeftPotentiometerService;
    Service<int16_t>* RightPotentiometerService;

    Service<int16_t>* LeftSwitchStateService;
    Service<int16_t>* RightSwitchStateService;

    Service<std::vector<ButtonState>>* ButtonsStatesService;

public:
    OutputController();

    void setup() override;

    void update();
};