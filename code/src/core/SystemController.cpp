#include "SystemController.h"
#include <Wire.h>

SystemController::SystemController() : IController(), LogicAlarm(20), UIRefreshAlarm(100)
{
    ;
}

void SystemController::pushToLog(String message)
{
    for(int i = 7; i >0; i--)
    {
        LogArray[i] = LogArray[i-1];
    }
    LogArray[0] = message;
}

void SystemController::setup()
{
    Serial.begin(115200);
    Mode = DeviceController::getInstance().getServiceOrCreate<CommunicationMode>("CommunicationMode");
    RadioSettingService = DeviceController::getInstance().getServiceOrCreate<RadioSetting>("RadioSetting");
    MixerSettingService = DeviceController::getInstance().getServiceOrCreate<MixerSetting>("MixerSetting");
    ScreenContentService = DeviceController::getInstance().getServiceOrCreate<std::array<String, 8>>("ScreenContent");

    EncoderButtonStateBuffer = DeviceController::getInstance().getBufferOrCreate<ButtonState>("EncoderButtonState");
    EncoderImpulsesService = DeviceController::getInstance().getServiceOrCreate<int>("EncoderImpulses");
    _ButtonsStatesService = DeviceController::getInstance().getServiceOrCreate<std::vector<ButtonState>>("ButtonsStates");

    _SaveModeTrigger = DeviceController::getInstance().getTriggerOrCreate("SaveModeTrigger");
    _SaveRadioSettingsTrigger = DeviceController::getInstance().getTriggerOrCreate("SaveRadioSettingsTrigger");
    _SaveMixerSettingsTrigger = DeviceController::getInstance().getTriggerOrCreate("SaveMixerSettingsTrigger"); 


    LogBuffer = DeviceController::getInstance().getBufferOrCreate<String>("Log");

    Wire.begin(PIN_SDA, PIN_SCL);
    Wire.setClock(100000); // Wymuszenie stabilnego zegara
    Wire.setTimeOut(50);

    _LeftPositionService = DeviceController::getInstance().getServiceOrCreate<Position>("LeftJoystickPosition");
    _RightPositionService = DeviceController::getInstance().getServiceOrCreate<Position>("RightJoystickPosition");
    LeftValueService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftValue");
    RightValueService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightValue");
    _LeftSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("LeftSwitchState");
    _RightSwitchStateService = DeviceController::getInstance().getServiceOrCreate<int16_t>("RightSwitchState");

}

void SystemController::update()
{
    if(currentRadioSetting != RadioSettingService->read())
        currentRadioSetting = RadioSettingService->read();
    if(currentMixerSetting != MixerSettingService->read())
        currentMixerSetting = MixerSettingService->read();

    if(!LogBuffer->empty())
    {
        pushToLog(LogBuffer->read());
        LogBuffer->pop();
    }

    int encoderDelta = 0;

    ///logics
    if(LogicAlarm.ready())
    {
        encoderDelta = EncoderImpulsesService->read() - lastEncoderImpulses;
        lastEncoderImpulses = EncoderImpulsesService->read();

        if(systemMode == SystemMode::MainPage)
        {

            if(!EncoderButtonStateBuffer->empty())
            {
                if(EncoderButtonStateBuffer->read() == ButtonState::Clicked)
                {
                    systemMode = SystemMode::Menu;
                    EncoderButtonStateBuffer->pop();
                }
            }
            
            if(encoderDelta > 0)
                systemMode = SystemMode::Log;

            if(Mode->read() == CommunicationMode::None)
            {
                ;
            }
            else if(Mode->read() == CommunicationMode::EspNow)
            {
                ;
            }
            else if(Mode->read() == CommunicationMode::Radio)
            {
                ;
            }
        }
        else if(systemMode == SystemMode::Log)
        {

            if(encoderDelta < 0)
                systemMode = SystemMode::MainPage;
        }
        else if(systemMode == SystemMode::Menu)
        {

            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(!EncoderButtonStateBuffer->empty())
            {
                if(EncoderButtonStateBuffer->read() == ButtonState::Clicked)
                {
                    systemMode = SystemMode::MainPage;
                    EncoderButtonStateBuffer->pop();
                }
            }

            if(currentChoosenPosition + encoderDelta >= 0 &&
                currentChoosenPosition + encoderDelta < 8)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                switch(currentChoosenPosition)
                {
                    case 0:
                    {
                        systemMode = SystemMode::ModeSetting;
                        currentChoosenPosition = 2;
                        break;
                    }
                    case 1:
                    {
                        systemMode = SystemMode::FreqSetting;
                        currentChoosenPosition = (currentRadioSetting.Frequency - 2401.0)/0.5;
                        break;
                    }
                    case 2:
                    {
                        systemMode = SystemMode::PowerSetting;
                        currentChoosenPosition = (currentRadioSetting.Power + 22);
                        break;
                    }
                    case 3:
                    {
                        systemMode = SystemMode::SfSetting;
                        currentChoosenPosition = currentRadioSetting.sf;
                        break;
                    }
                    case 4:
                    {
                        systemMode = SystemMode::BwSetting;
                        currentChoosenPosition = 0;
                        break;
                    }
                    case 5:
                    {
                        systemMode = SystemMode::MixerSetting;
                        currentChoosenPosition = 0;
                        break;
                    }
                    case 6:
                    {
                        systemMode = SystemMode::SourceList;
                        currentChoosenPosition = 1;
                        break;
                    }
                }
            }
        }
        else if(systemMode == SystemMode::ModeSetting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 3 &&
                currentChoosenPosition + encoderDelta < 5)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                if(currentChoosenPosition == 3)
                {
                    Mode->publish(CommunicationMode::EspNow);
                    currentChoosenPosition = 0;
                    systemMode = SystemMode::Menu;
                    
                    _SaveModeTrigger->emit();
                    
                    return;
                }
                else if(currentChoosenPosition == 4)
                {
                    Mode->publish(CommunicationMode::Radio);
                    currentChoosenPosition = 0;
                    systemMode = SystemMode::Menu;
                    
                    _SaveModeTrigger->emit();
                    
                    return;
                }
            }

        }

        else if(systemMode == SystemMode::FreqSetting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 0 &&
                currentChoosenPosition + encoderDelta < 163)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                currentRadioSetting.Frequency = 2401.0 + currentChoosenPosition * 0.5;
                RadioSettingService->publish(currentRadioSetting);
                systemMode = SystemMode::Menu;

                _SaveRadioSettingsTrigger->emit();

                currentChoosenPosition = 0;
                return;
            }

        }
        else if(systemMode == SystemMode::PowerSetting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 4 &&
                currentChoosenPosition + encoderDelta <= 20)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                currentRadioSetting.Power = -22 + currentChoosenPosition;
                RadioSettingService->publish(currentRadioSetting);
                systemMode = SystemMode::Menu;

                _SaveRadioSettingsTrigger->emit();

                currentChoosenPosition = 0;
                return;
            }

        }
        else if(systemMode == SystemMode::SfSetting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 5 &&
                currentChoosenPosition + encoderDelta <= 12)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                currentRadioSetting.sf = currentChoosenPosition;
                RadioSettingService->publish(currentRadioSetting);
                systemMode = SystemMode::Menu;

                _SaveRadioSettingsTrigger->emit();

                currentChoosenPosition = 0;
                return;
            }

        }
        else if(systemMode == SystemMode::BwSetting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 0 &&
                currentChoosenPosition + encoderDelta <= 3)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                switch(currentChoosenPosition)
                {
                    case 0:
                    {
                        currentRadioSetting.bw = 203.125;
                        break;
                    }
                    case 1:
                    {
                        currentRadioSetting.bw = 406.25;
                        break;
                    }
                    case 2:
                    {
                        currentRadioSetting.bw = 812.5;
                        break;
                    }
                    case 3:
                    {
                        currentRadioSetting.bw = 1625.0;
                        break;
                    }
                }

                RadioSettingService->publish(currentRadioSetting);
                systemMode = SystemMode::Menu;

                _SaveRadioSettingsTrigger->emit();

                currentChoosenPosition = 0;
                return;
            }

        }


        ////mixer
        else if(systemMode == SystemMode::MixerSetting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 0 &&
                currentChoosenPosition + encoderDelta <= 15)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                channelToChoose = currentChoosenPosition;

                currentChoosenPosition = uint8_t(currentMixerSetting.channelMap[currentChoosenPosition]);

                systemMode = SystemMode::SourceChoosing;

                return;
            }

        }
        else if(systemMode == SystemMode::SourceChoosing)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::MixerSetting;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 0 &&
                currentChoosenPosition + encoderDelta <= 16)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                currentMixerSetting.channelMap[channelToChoose] = InputSource(currentChoosenPosition);

                MixerSettingService->publish(currentMixerSetting);

                _SaveMixerSettingsTrigger->emit();

                systemMode = SystemMode::MixerSetting;
                currentChoosenPosition = 0;
                return;
            }

        }

        else if(systemMode == SystemMode::SourceList)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked)
            {
                systemMode = SystemMode::Menu;
                currentChoosenPosition = 0;
            }

            if(currentChoosenPosition + encoderDelta >= 1 &&
                currentChoosenPosition + encoderDelta <= 15)
                currentChoosenPosition += encoderDelta;

            if(buttonStates[5] == ButtonState::Clicked)
            {
                sourceToTest = currentChoosenPosition;

                systemMode = SystemMode::SourceTesting;
                currentChoosenPosition = 0;
                return;
            }

        }

        else if(systemMode == SystemMode::SourceTesting)
        {
            std::vector<ButtonState> buttonStates = _ButtonsStatesService->read();

            if(buttonStates[1] == ButtonState::Clicked && sourceToTest < 11)
            {
                systemMode = SystemMode::SourceList;
                currentChoosenPosition = sourceToTest;
            }
            if(!EncoderButtonStateBuffer->empty())
            {
                if(EncoderButtonStateBuffer->read() == ButtonState::Clicked)
                {
                    systemMode = SystemMode::SourceList;
                    EncoderButtonStateBuffer->pop();
                    currentChoosenPosition = sourceToTest;
                }
            }

        }


    }


    ///graphics
    if(UIRefreshAlarm.ready())
    {
        std::array<String, 8> content = {"", "", "", "", "", "", "", ""};
        if(systemMode == SystemMode::MainPage)
        {
            content[0] = "Tryb pracy:  ";

            if(Mode->read() == CommunicationMode::None)
            {
                content[0] += "None";
                content[1] = "";
                content[2] = "";
            }
            else if(Mode->read() == CommunicationMode::EspNow)
            {
                content[0] += "Esp-now";
                content[1] = "";
                content[2] = "";
            }
            else if(Mode->read() == CommunicationMode::Radio)
            {
                content[0] += "Radio";
                content[1] = "Czestotliwosc: ";
                content[1] += String(currentRadioSetting.Frequency);
                content[2] = "Moc:  ";
                content[2] += String(currentRadioSetting.Power + 22);
            }

            content[3] = "--Log";
            for(int i = 0; i < 16; i++)
                content[3] += "-";


            content[4] += LogArray[2];
            content[5] = LogArray[1];
            content[6] = LogArray[0];
            content[7] = "  Menu ";
            content[7] += (char)16;
            content[7] += (char)9;
            content[7] += "  Log ";
            content[7] += (char)16;
            content[7] += (char)16;
            content[7] += (char)9;
        }
        else if(systemMode == SystemMode::Log)
        {
            for(int i = 7; i >= 0; i--)
                content[7-i] += LogArray[i];
        }
        else if(systemMode == SystemMode::Menu)
        {
            content[currentChoosenPosition] = "#";

            content[0] += "Tryb pracy: ";

            if(Mode->read() == CommunicationMode::None)
                content[0] += "None";
            else if(Mode->read() == CommunicationMode::EspNow)
                content[0] += "Esp-now";
            else if(Mode->read() == CommunicationMode::Radio)
                content[0] += "Radio";

            content[1] += "Czestotliwosc: " + String(currentRadioSetting.Frequency);
            content[2] += "Moc:  " + String(currentRadioSetting.Power + 22);
            content[3] += "Spreading Factor:  " + String(currentRadioSetting.sf);
            content[4] += "Bandwidth:  " + String(currentRadioSetting.bw);
            content[5] += "Mixer";
            content[6] += "Test zrodla";
        }
        else if(systemMode == SystemMode::ModeSetting)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = "  Mode:";
            content[3] = "        Esp-now";
            content[4] = "        Radio";

            content[currentChoosenPosition] = "#" + content[currentChoosenPosition];

        }
        else if(systemMode == SystemMode::FreqSetting)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = "  Czestotliwosc:";
            content[3] = "        " + String(2401.0 + currentChoosenPosition * 0.5);
            content[4] = "                MHz        ";

            content[3] = "#" + content[3];

        }
        else if(systemMode == SystemMode::PowerSetting)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = "  Moc:";
            content[3] = "      ~" + String(currentChoosenPosition) + "/20";
            content[4] = "                dBm        ";

            content[3] = "#" + content[3];

        }
        else if(systemMode == SystemMode::SfSetting)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = "  SF:";
            content[3] = "      " + String(currentChoosenPosition) + "/12";

            content[3] = "#" + content[3];

        }

        else if(systemMode == SystemMode::BwSetting)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = "  Bandwidth:";
            
            switch(currentChoosenPosition)
            {
                case 0:
                    {
                        content[3] = "      " + String(203.125) + "kHz    ";
                        break;
                    }
                    case 1:
                    {
                        content[3] = "      " + String(406.25) + "kHz    ";
                        break;
                    }
                    case 2:
                    {
                        content[3] = "      " + String(812.5) + "kHz    ";
                        break;
                    }
                    case 3:
                    {
                        content[3] = "      " + String(1625.0) + "kHz    ";
                        break;
                    }
            }

            content[3] = "#" + content[3];

        }

        else if(systemMode == SystemMode::MixerSetting)
        {
            if(currentChoosenPosition < 8)
            {   
                for(int i = 0; i < 8; i++)
                    content[i] = "CH" + String(i) + ": " + INPUT_NAMES[uint8_t(currentMixerSetting.channelMap[i])];

                content[currentChoosenPosition] = "#" + content[currentChoosenPosition];
            }
            else if(currentChoosenPosition >= 8)
            {
                for(int i = 0; i < 8; i++)
                    content[i] = "CH" + String(i+8) + ": " + INPUT_NAMES[uint8_t(currentMixerSetting.channelMap[i+8])];

                content[currentChoosenPosition-8] = "#" + content[currentChoosenPosition-8];
            }

        }

        else if(systemMode == SystemMode::SourceChoosing)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = "  Zrodlo: ";

            content[3] = String("#      ") + INPUT_NAMES[currentChoosenPosition];
        }

        ///source testing

        else if(systemMode == SystemMode::SourceList)
        {
            if(currentChoosenPosition < 8)
            {   
                for(int i = 0; i < 8; i++)
                    content[i] = INPUT_NAMES[i];

                content[currentChoosenPosition] = "#" + content[currentChoosenPosition];
            }
            else if(currentChoosenPosition >= 8)
            {
                for(int i = 0; i < 8; i++)
                    content[i] = INPUT_NAMES[i+8];

                content[currentChoosenPosition-8] = "#" + content[currentChoosenPosition-8];
            }
        }

        else if(systemMode == SystemMode::SourceTesting)
        {
            for(int i = 0; i < 8; i++)
                content[i] = "";

            content[2] = String("  ") + INPUT_NAMES[sourceToTest];

            content[3] = String("#      ");

            switch(sourceToTest)
            {
                case 1:
                {
                    content[3] += String(_LeftPositionService->read().x);
                    break;
                }
                case 2:
                {
                    content[3] += String(_LeftPositionService->read().y);
                    break;
                }
                case 3:
                {
                    content[3] += String(_LeftPositionService->read().button_state);
                    break;
                }

                case 4:
                {
                    content[3] += String(_RightPositionService->read().x);
                    break;
                }
                case 5:
                {
                    content[3] += String(_RightPositionService->read().y);
                    break;
                }
                case 6:
                {
                    content[3] += String(_RightPositionService->read().button_state);
                    break;
                }

                case 7:
                {
                    content[3] += String(LeftValueService->read());
                    break;
                }

                case 8:
                {
                    content[3] += String(RightValueService->read());
                    break;
                }

                case 9:
                {
                    content[3] += String(_LeftSwitchStateService->read());
                    break;
                }
                case 10:
                {
                    content[3] += String(_RightSwitchStateService->read());
                    break;
                }
                case 11: case 12: case 13: case 14: case 15: case 16:
                {
                    content[3] += String(int(_ButtonsStatesService->read()[sourceToTest-11]));
                    break;
                }
                default:
                {
                    content[3] += "NONE";
                }
            }
        }


        ScreenContentService->publish(content);
    }
}