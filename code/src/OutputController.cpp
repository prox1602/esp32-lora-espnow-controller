#include "OutputController.h"

OutputController::OutputController() : IController(), OutputAlarm(20)
{
    ;
}

void OutputController::setup()
{
    MessageService = DeviceController::getInstance().getServiceOrCreate<Package>("Message");
    MixerSettingService = DeviceController::getInstance().getServiceOrCreate<MixerSetting>("MixerSetting");

    LeftJoystickService = DeviceController::getInstance().getServiceOrCreate<Position>("LeftJoystickPosition");
    RightJoystickService = DeviceController::getInstance().getServiceOrCreate<Position>("RightJoystickPosition");

    LeftPotentiometerService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftValue");
    RightPotentiometerService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightValue");

    LeftSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftSwitchState");
    RightSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightSwitchState");

    ButtonsStatesService = DeviceController::getInstance().getServiceOrCreate<std::vector<ButtonState>>("ButtonsStates");

    inputReaders[(int)InputSource::NONE] = []() -> int16_t {return 0;};

    inputReaders[(int)InputSource::JOY_LEFT_X] = [this]() -> int16_t {
        return LeftJoystickService->read().x;
    };

    inputReaders[(int)InputSource::JOY_LEFT_Y] = [this]() -> int16_t {
        return LeftJoystickService->read().y;
    };

    inputReaders[(int)InputSource::JOY_LEFT_B] = [this]() -> int16_t {
        return LeftJoystickService->read().button_state;
    };

    //

    inputReaders[(int)InputSource::JOY_RIGHT_X] = [this]() -> int16_t {
        return RightJoystickService->read().x;
    };

    inputReaders[(int)InputSource::JOY_RIGHT_Y] = [this]() -> int16_t {
        return RightJoystickService->read().y;
    };

    inputReaders[(int)InputSource::JOY_RIGHT_B] = [this]() -> int16_t {
        return RightJoystickService->read().button_state;
    };

    //

    inputReaders[(int)InputSource::POTENTIOMETR_A] = [this]() -> int16_t {
        return LeftPotentiometerService->read();
    };

    inputReaders[(int)InputSource::POTENTIOMETR_B] = [this]() -> int16_t {
        return RightPotentiometerService->read();
    };

    //
    
    inputReaders[(int)InputSource::SWITCH_A] = [this]() -> int16_t {
        return LeftSwitchStateService->read();
    };

    inputReaders[(int)InputSource::SWITCH_B] = [this]() -> int16_t {
        return RightSwitchStateService->read();
    };

    //
    
    inputReaders[(int)InputSource::BUTTON_1] = [this]() -> int16_t {
        auto states = ButtonsStatesService->read();
        if(states.size() > 0) return states[0];
        return 0;
    };

    inputReaders[(int)InputSource::BUTTON_2] = [this]() -> int16_t {
        auto states = ButtonsStatesService->read();
        if(states.size() > 1) return states[1];
        return 0;
    };

    inputReaders[(int)InputSource::BUTTON_3] = [this]() -> int16_t {
        auto states = ButtonsStatesService->read();
        if(states.size() > 2) return states[2];
        return 0;
    };

    inputReaders[(int)InputSource::BUTTON_4] = [this]() -> int16_t {
        auto states = ButtonsStatesService->read();
        if(states.size() > 3) return states[3];
        return 0;
    };

    inputReaders[(int)InputSource::BUTTON_5] = [this]() -> int16_t {
        auto states = ButtonsStatesService->read();
        if(states.size() > 4) return states[4];
        return 0;
    };

    inputReaders[(int)InputSource::BUTTON_6] = [this]() -> int16_t {
        auto states = ButtonsStatesService->read();
        if(states.size() > 5) return states[5];
        return 0;
    };
}

void OutputController::update()
{

    if(OutputAlarm.ready())
    {
        Package message;

        if(currentSetting != MixerSettingService->read())
        {
            currentSetting = MixerSettingService->read();
        }

        for(int i = 0; i < 16; i++)
        {
            InputSource src = currentSetting.channelMap[i];

            if(inputReaders[(int)src])
            {
                message.channels[i] = inputReaders[(int)src]();
            }
            else
            {
                message.channels[i] = 0;
            }
        }

        MessageService->publish(message);
    }
}